#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "player.h"

/* Create a fresh session or release all the memory it owns. */
Game *game_create(void);
void game_destroy(Game *game);

/* Enter starts the first wave. P switches between play and pause. */
void game_handle_keys(Game *game, bool start_pressed, bool pause_pressed);

/* Restart is only available on the pause and result screens. */
bool game_can_restart(const Game *game);

/* Advance one frame, check for defeat and handle wave completion or victory. */
void game_update(Game *game, const PlayerInput *input, float dt);

#endif /* GAME_H */
