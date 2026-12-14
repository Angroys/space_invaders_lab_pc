#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "hud.h"

/* Keep the game in 800 x 600 coordinates on any display. */
static void draw_frame(const Game *game)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    float scale = (float)width / SCREEN_WIDTH;

    /* Use the smaller scale so the whole playfield fits without stretching. */
    if (SCREEN_HEIGHT * scale > height) {
        scale = (float)height / SCREEN_HEIGHT;
    }

    Camera2D camera = {0};
    camera.zoom = scale;
    camera.offset.x = (width - SCREEN_WIDTH * scale) / 2;
    camera.offset.y = (height - SCREEN_HEIGHT * scale) / 2;

    BeginDrawing();
    ClearBackground((Color){ 12, 10, 30, 255 });
    BeginMode2D(camera);
    hud_draw(game);
    EndMode2D();
    EndDrawing();
}

int main(void)
{
    Game *game = game_create();
    if (game == NULL) {
        fprintf(stderr, "Could not create the game.\n");
        return 1;
    }

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Invaders");
    SetTargetFPS(TARGET_FPS);

    int exit_code = 0;
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        /* F works on every screen without changing the game state. */
        if (IsKeyPressed(KEY_F)) {
            ToggleBorderlessWindowed();
        }

        /* Menu actions happen once per press. Movement and fire can be held. */
        PlayerInput input = player_read_input();
        bool start = IsKeyPressed(KEY_ENTER);
        bool pause = IsKeyPressed(KEY_P);
        bool restart = IsKeyPressed(KEY_R);

        if (restart && game_can_restart(game)) {
            /* A restart uses the same initialization as a fresh launch. */
            game_destroy(game);
            game = game_create();
            if (game == NULL) {
                fprintf(stderr, "Could not restart the game.\n");
                exit_code = 1;
                break;
            }
            game->screen = SCREEN_PLAYING;
        } else {
            game_handle_keys(game, start, pause);
            game_update(game, &input, dt);
        }

        if (game->quit_requested) {
            fprintf(stderr, "Could not allocate enemies for the next wave.\n");
            exit_code = 1;
            break;
        }

        draw_frame(game);
    }

    CloseWindow();
    game_destroy(game);
    return exit_code;
}
