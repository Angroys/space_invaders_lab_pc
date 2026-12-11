#ifndef BULLETS_H
#define BULLETS_H

/*
 * bullets.h - fixed-capacity bullet pool on the heap.
 *
 * Used for both player bullets and enemy bullets: the pool itself
 * doesn't care who fired, only the velocity is different.
 */

#include <stdbool.h>
#include "types.h"

/* Allocates `capacity` empty slots. Returns false if calloc failed. */
bool pool_create(BulletPool *pool, int capacity);

/* Frees the slots and zeroes the pool. Safe to call twice. */
void pool_destroy(BulletPool *pool);

/*
 * Puts a bullet into the first free slot.
 * Returns false (and does nothing) if every slot is busy.
 */
bool pool_fire(BulletPool *pool, Vector2 position, Vector2 velocity);

/* Moves active bullets by velocity * dt and frees the ones that left the play area. */
void pool_update(BulletPool *pool, float dt);

/*
 * Frees one slot, for example after a hit.
 * Does nothing if the slot is already free, so one bullet
 * can never be "used up" twice.
 */
void pool_remove(BulletPool *pool, int index);

/* Frees every slot without releasing memory (between waves, on restart). */
void pool_clear(BulletPool *pool);

/* Hitbox of one bullet, for CheckCollisionRecs. */
Rectangle bullet_rect(const Bullet *bullet);

/* Draws every active bullet as a filled rectangle. */
void pool_draw(const BulletPool *pool, Color color);

#endif /* BULLETS_H */
