#include "hud.h"
#include "bullets.h"
#include "formation.h"
#include "player.h"

/* Measure each label so it stays centered even when the score changes. */
static void centered(const char *text, int y, int size, Color color)
{
    int x = (SCREEN_WIDTH - MeasureText(text, size)) / 2;
    DrawText(text, x, y, size, color);
}

static void draw_menu(void)
{
    centered("SPACE INVADERS", 145, 58, SKYBLUE);
    centered("Survive all three waves", 225, 22, RAYWHITE);
    centered("ENTER to start", 305, 30, GOLD);
    centered("A/D or arrows to move     SPACE to shoot", 420, 19, RAYWHITE);
    centered("P to pause     F fullscreen     ESC to quit", 457, 18, LIGHTGRAY);
}

static void draw_playfield(const Game *game)
{
    formation_draw(&game->formation);
    pool_draw(&game->player_bullets, (Color){ 255, 170, 210, 255 });
    pool_draw(&game->enemy_bullets, (Color){ 200, 180, 255, 255 });
    player_draw(&game->player);

    DrawText(TextFormat("Wave: %d / %d", game->wave, MAX_WAVES), 15, 10, 20, RAYWHITE);
    DrawText(TextFormat("Score: %d", game->score), 220, 10, 20, RAYWHITE);
    DrawText(TextFormat("HP: %d", game->player.lives), 430, 10, 20, RAYWHITE);
    DrawText("P pause   F fullscreen   ESC quit", 505, 12, 16, LIGHTGRAY);
}

void hud_draw(const Game *game)
{
    /* The main menu has no playfield behind it. */
    if (game->screen == SCREEN_START) {
        draw_menu();
        return;
    }

    draw_playfield(game);
    if (game->screen == SCREEN_PLAYING) {
        return;
    }

    /* Keep the frozen scene visible behind the pause and result screens. */
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
    if (game->screen == SCREEN_PAUSED) {
        centered("PAUSED", 200, 48, SKYBLUE);
        centered("P to resume", 280, 24, RAYWHITE);
    } else if (game->screen == SCREEN_WON) {
        centered("YOU WIN!", 200, 48, GREEN);
        centered(TextFormat("Final score: %d", game->score), 280, 24, RAYWHITE);
    } else if (game->screen == SCREEN_LOST) {
        centered("GAME OVER", 200, 48, RED);
        if (game->loss_reason == LOSS_INVADED) {
            centered("Enemies reached your zone", 270, 22, RAYWHITE);
        } else {
            centered("No lives left", 270, 22, RAYWHITE);
        }
        centered(TextFormat("Final score: %d", game->score), 310, 20, RAYWHITE);
    }
    centered("R to restart     ESC to quit", 380, 18, GOLD);
}
