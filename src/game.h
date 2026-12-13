#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "player.h"

/* Advance one frame and check both ways the player can lose. */
void game_update(Game *game, const PlayerInput *input, float dt);

#endif /* GAME_H */
