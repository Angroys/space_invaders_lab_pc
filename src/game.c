#include "game.h"
#include "bullets.h"
#include "formation.h"
#include "collisions.h"

void game_update(Game *game, const PlayerInput *input, float dt)
{
    /* Keep drawing the last frame after a loss, but stop movement and timers. */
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

    /* If both events happen together, show the loss of the last life. */
    if (game->player.lives <= 0) {
        game->loss_reason = LOSS_NO_LIVES;
        game->screen = SCREEN_LOST;
    } else if (invaded) {
        game->loss_reason = LOSS_INVADED;
        game->screen = SCREEN_LOST;
    }
}
