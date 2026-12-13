#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "player.h"

/* Advance one frame, check for defeat and handle wave completion or victory. */
void game_update(Game *game, const PlayerInput *input, float dt);

#endif /* GAME_H */
