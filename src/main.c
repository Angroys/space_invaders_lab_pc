/* Read input, update the game and draw the current screen. */
#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "types.h"
#include "bullets.h"
#include "player.h"
#include "formation.h"
#include "game.h"

/* Show why the game ended over the frozen play area. */
static void draw_loss(LossReason reason)
{
    const char *message = "No lives left";
    if (reason == LOSS_INVADED) {
        message = "Enemies reached your zone";
    }

    int center = SCREEN_WIDTH / 2;
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
    DrawText("GAME OVER", center - MeasureText("GAME OVER", 48) / 2, 225, 48, RED);
    DrawText(message, center - MeasureText(message, 24) / 2, 292, 24, RAYWHITE);
    DrawText("ESC to quit", center - MeasureText("ESC to quit", 18) / 2, 345, 18, LIGHTGRAY);
}

/* Display the final score, including the last enemy of wave three. */
static void draw_win(int score)
{
    int center = SCREEN_WIDTH / 2;
    const char *result = TextFormat("Final score: %d", score);

    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
    DrawText("YOU WIN!", center - MeasureText("YOU WIN!", 48) / 2, 225, 48, GREEN);
    DrawText(result, center - MeasureText(result, 24) / 2, 292, 24, RAYWHITE);
    DrawText("ESC to quit", center - MeasureText("ESC to quit", 18) / 2, 345, 18, LIGHTGRAY);
}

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

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Invaders");
    SetTargetFPS(TARGET_FPS);

    int exit_code = 0;
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        /* input */
        PlayerInput input = player_read_input();

        game_update(game, &input, dt);
        if (game->quit_requested) {
            fprintf(stderr, "Could not allocate enemies for the next wave.\n");
            exit_code = 1;
            break;
        }

        /* draw */
        BeginDrawing();
        ClearBackground((Color){ 12, 10, 30, 255 });

        formation_draw(&game->formation);
        pool_draw(&game->player_bullets, (Color){ 255, 170, 210, 255 });
        pool_draw(&game->enemy_bullets, (Color){ 200, 180, 255, 255 });
        player_draw(&game->player);

        DrawText(TextFormat("Wave: %d / %d", game->wave, MAX_WAVES),
                 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Score: %d", game->score), 230, 10, 18, RAYWHITE);
        DrawText(TextFormat("HP: %d", game->player.lives), 365, 10, 18, RAYWHITE);
        DrawText("A/D move   SPACE shoot   ESC quit",
                 450, 10, 16, GRAY);

        if (game->screen == SCREEN_LOST) {
            draw_loss(game->loss_reason);
        } else if (game->screen == SCREEN_WON) {
            draw_win(game->score);
        }

        EndDrawing();
    }

    CloseWindow();

    pool_destroy(&game->player_bullets);
    pool_destroy(&game->enemy_bullets);
    formation_destroy(&game->formation);
    free(game);
    return exit_code;
}
