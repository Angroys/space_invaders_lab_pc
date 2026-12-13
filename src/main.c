#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "hud.h"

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

        BeginDrawing();
        ClearBackground((Color){ 12, 10, 30, 255 });
        hud_draw(game);
        EndDrawing();
    }

    CloseWindow();
    game_destroy(game);
    return exit_code;
}
