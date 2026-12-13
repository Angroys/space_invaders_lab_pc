#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "types.h"

/* Check player shots against living enemies and update the score. */
void check_player_bullets(Game *game);

/* Remove enemy shots that hit the player and apply damage if vulnerable. */
void check_enemy_bullets(Game *game);

#endif /* COLLISIONS_H */
