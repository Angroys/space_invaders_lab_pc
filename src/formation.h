#ifndef FORMATION_H
#define FORMATION_H

#include "types.h"

/*
 * formation.h - enemy grid, synchronous movement, enemy fire and waves.
 *
 * Owns the heap-allocated Enemy array inside Formation. A new wave calls
 * formation_start_wave(), which frees the previous block (if any) and
 * allocates a fresh one sized rows * cols.
 */

/*
 * Allocate the enemy array and lay the grid out for the given wave.
 * wave is 1..MAX_WAVES. Difficulty (speed, fire interval) scales with wave.
 * Returns true on success, false if allocation failed.
 */
bool formation_start_wave(Formation *f, int wave);

/* Free the enemy array. Safe to call on a zero-initialised Formation. */
void formation_destroy(Formation *f);

/*
 * Advance the formation one frame:
 *   - moves every alive enemy by speed * direction * dt on the x axis,
 *   - if any alive enemy touches a wall, flips direction and drops by
 *     FORMATION_DROP (once per wall contact, via edge_latched),
 *   - decrements the fire timer and fires one bullet from a random
 *     bottom-most alive enemy when it hits zero.
 *
 * Returns true if any alive enemy has reached PLAYER_ZONE_Y (the player
 * has been invaded). The caller handles the loss transition.
 */
bool formation_update(Formation *f, BulletPool *enemy_bullets, float dt);

/* Draw every alive enemy. Colour and sprite come from EnemyType. */
void formation_draw(const Formation *f);

/* Mark an enemy dead and decrement alive_count. Index is row*cols + col. */
void formation_kill(Formation *f, int index);

/* True once every enemy in the wave is dead. */
bool formation_cleared(const Formation *f);

/* Point value for a given enemy type (30 / 20 / 10). */
int enemy_points(EnemyType type);

#endif /* FORMATION_H */
