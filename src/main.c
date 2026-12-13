/*
 * TEMPORARY test harness for the player and the bullet pool.
 * Shows the ship, its bullets, the enemy formation and enemy bullets.
 * Player shots now score points. Enemy shots cost a life unless the ship is blinking.
 *
 * Controls: A/D or arrows to move, Space to shoot, Esc to quit.
 */

#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "types.h"
#include "bullets.h"
#include "player.h"
#include "formation.h"
#include "collisions.h"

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

        /* update */
        player_update(&game->player, &input, &game->player_bullets, dt);
        pool_update(&game->player_bullets, dt);
        formation_update(&game->formation, &game->enemy_bullets, dt);
        pool_update(&game->enemy_bullets, dt);

        /* Check hits after all objects have moved for this frame. */
        check_player_bullets(game);
        check_enemy_bullets(game);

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
        DrawText(TextFormat("Score: %d", game->score), 230, 10, 18, RAYWHITE);
        DrawText(TextFormat("HP: %d", game->player.lives), 365, 10, 18, RAYWHITE);
        DrawText("A/D move   SPACE shoot   ESC quit",
                 450, 10, 16, GRAY);

        EndDrawing();
    }

    CloseWindow();

    pool_destroy(&game->player_bullets);
    pool_destroy(&game->enemy_bullets);
    formation_destroy(&game->formation);
    free(game);
    return 0;
}
