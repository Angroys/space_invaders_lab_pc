/*
 * TEMPORARY test harness for the player and the bullet pool.
 * Shows the ship, its bullets, the enemy formation and enemy bullets.
 * No collisions, lives or game states yet: that's the game module,
 * which will replace this file.
 *
 * Controls: A/D or arrows to move, Space to shoot, H = pretend hit
 * (starts invulnerability so you can see the blink), Esc to quit.
 */

#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "types.h"
#include "bullets.h"
#include "player.h"
#include "formation.h"

int main(void)
{
    Game *game = calloc(1, sizeof(Game));
    if (game == NULL) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }

    if (!pool_create(&game->player_bullets, PLAYER_BULLET_CAPACITY) ||
        !pool_create(&game->enemy_bullets, ENEMY_BULLET_CAPACITY) ||
        !formation_start_wave(&game->formation, 1)) {
        fprintf(stderr, "Out of memory\n");
        pool_destroy(&game->player_bullets);
        pool_destroy(&game->enemy_bullets);
        formation_destroy(&game->formation);
        free(game);
        return 1;
    }

    player_init(&game->player);
    game->wave = 1;
    game->screen = SCREEN_PLAYING;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Invaders - player test");
    SetTargetFPS(TARGET_FPS);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        /* input */
        PlayerInput input = player_read_input();
        if (IsKeyPressed(KEY_H)) {
            game->player.invuln_timer = PLAYER_INVULN_TIME;
        }

        /* update */
        player_update(&game->player, &input, &game->player_bullets, dt);
        pool_update(&game->player_bullets, dt);
        formation_update(&game->formation, &game->enemy_bullets, dt);
        pool_update(&game->enemy_bullets, dt);

        /* draw */
        BeginDrawing();
        ClearBackground((Color){ 12, 10, 30, 255 });

        formation_draw(&game->formation);
        pool_draw(&game->player_bullets, (Color){ 255, 170, 210, 255 });
        pool_draw(&game->enemy_bullets, (Color){ 200, 180, 255, 255 });
        player_draw(&game->player);

        DrawText(TextFormat("player bullets: %d / %d",
                            game->player_bullets.active_count,
                            game->player_bullets.capacity),
                 10, 10, 20, RAYWHITE);
        DrawText("A/D move   SPACE shoot   H test blink",
                 360, 10, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();

    pool_destroy(&game->player_bullets);
    pool_destroy(&game->enemy_bullets);
    formation_destroy(&game->formation);
    free(game);
    return 0;
}
