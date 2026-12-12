#ifndef PLAYER_H
#define PLAYER_H

/*
 * player.h - the player's ship: input, movement, shooting, drawing.
 *
 * Input, update and drawing are separate functions on purpose:
 * player_read_input only looks at the keyboard, player_update only
 * changes numbers, player_draw only draws.
 */

#include <stdbool.h>
#include "types.h"

/* What the player wants to do this frame. */
typedef struct {
    bool left;
    bool right;
    bool fire;
} PlayerInput;

/* Puts the ship at the bottom centre with full lives and no timers running. */
void player_init(Player *player);

/* Reads the keyboard: A / Left, D / Right, Space to fire. */
PlayerInput player_read_input(void);

/*
 * Moves the ship, keeps it inside the play area, counts down timers
 * and fires into `bullets` when the cooldown allows it.
 */
void player_update(Player *player, const PlayerInput *input,
                   BulletPool *bullets, float dt);

/* True while the ship is blinking after a hit. */
bool player_is_invulnerable(const Player *player);

/* Draws the ship. While invulnerable it blinks. */
void player_draw(const Player *player);

#endif /* PLAYER_H */
