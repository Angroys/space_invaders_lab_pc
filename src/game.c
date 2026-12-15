#include <stdlib.h>
#include "game.h"
#include "bullets.h"
#include "formation.h"
#include "collisions.h"

void game_destroy(Game *game)
{
    if (game == NULL) {
        return;
    }

    /* Free the arrays before freeing the Game that holds their pointers. */
    pool_destroy(&game->player_bullets);
    pool_destroy(&game->enemy_bullets);
    formation_destroy(&game->formation);
    free(game);
}

Game *game_create(void)
{
    /* calloc starts the score at zero and makes partial cleanup safe. */
    Game *game = calloc(1, sizeof(Game));
    if (game == NULL) {
        return NULL;
    }

    game->wave = 1;
    game->screen = SCREEN_START;
    game->loss_reason = LOSS_NONE;
    player_init(&game->player);

    if (!pool_create(&game->player_bullets, PLAYER_BULLET_CAPACITY) ||
        !pool_create(&game->enemy_bullets, ENEMY_BULLET_CAPACITY) ||
        !formation_start_wave(&game->formation, game->wave)) {
        game_destroy(game);
        return NULL;
    }

    return game;
}

void game_handle_keys(Game *game, bool start_pressed, bool pause_pressed)
{
    /* Use one branch per frame so a single press cannot pause and resume. */
    if (game->screen == SCREEN_START && start_pressed) {
        game->screen = SCREEN_PLAYING;
    } else if (game->screen == SCREEN_PLAYING && pause_pressed) {
        game->screen = SCREEN_PAUSED;
    } else if (game->screen == SCREEN_PAUSED && pause_pressed) {
        game->screen = SCREEN_PLAYING;
    }
}

bool game_can_restart(const Game *game)
{
    return game->screen == SCREEN_PAUSED ||
           game->screen == SCREEN_WON ||
           game->screen == SCREEN_LOST;
}

/* Called once, after the last living enemy has been defeated. */
static void finish_wave(Game *game)
{
    /* Clear both sides so old shots cannot hit anyone in the next wave. */
    pool_clear(&game->player_bullets);
    pool_clear(&game->enemy_bullets);

    /* Keep the final wave number and score on the victory screen. */
    if (game->wave == MAX_WAVES) {
        game->screen = SCREEN_WON;
        return;
    }

    /* Only rebuild the enemy formation. The player keeps HP and score. */
    int next_wave = game->wave + 1;
    if (!formation_start_wave(&game->formation, next_wave)) {
        /* Let main release the remaining memory if allocation fails. */
        game->quit_requested = true;
        return;
    }

    game->wave = next_wave;
}

void game_update(Game *game, const PlayerInput *input, float dt)
{
    /* The menu, pause and result screens must freeze all movement and timers. */
    if (game->screen != SCREEN_PLAYING) {
        return;
    }

    player_update(&game->player, input, &game->player_bullets, dt);
    pool_update(&game->player_bullets, dt);

    /* formation_update moves the enemies and checks their bottom edge.
       Save its result so the formation only moves once per frame. */
    bool invaded = formation_update(&game->formation, &game->enemy_bullets, dt);
    pool_update(&game->enemy_bullets, dt);

    /* Resolve hits first so the last shot can change HP and score this frame. */
    check_player_bullets(game);
    check_enemy_bullets(game);

    /* Defeat takes priority if the last enemy and the player fall together. */
    if (game->player.lives <= 0) {
        game->loss_reason = LOSS_NO_LIVES;
        game->screen = SCREEN_LOST;
    } else if (invaded) {
        game->loss_reason = LOSS_INVADED;
        game->screen = SCREEN_LOST;
    } else if (formation_cleared(&game->formation)) {
        finish_wave(game);
    }
}
