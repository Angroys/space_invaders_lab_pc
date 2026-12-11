#include <stdlib.h>
#include "bullets.h"

bool pool_create(BulletPool *pool, int capacity)
{
    pool->items = NULL;
    pool->capacity = 0;
    pool->active_count = 0;

    if (capacity <= 0) {
        return false;
    }

    /* calloc zeroes the memory, so every slot starts with active = false */
    pool->items = calloc((size_t)capacity, sizeof(Bullet));
    if (pool->items == NULL) {
        return false;
    }

    pool->capacity = capacity;
    return true;
}

void pool_destroy(BulletPool *pool)
{
    free(pool->items);      /* free(NULL) is fine */
    pool->items = NULL;     /* so a second destroy doesn't double free */
    pool->capacity = 0;
    pool->active_count = 0;
}

bool pool_fire(BulletPool *pool, Vector2 position, Vector2 velocity)
{
    if (pool->items == NULL || pool->active_count >= pool->capacity) {
        return false;       /* pool is full, the shot just doesn't happen */
    }

    for (int i = 0; i < pool->capacity; i++) {
        Bullet *b = &pool->items[i];
        if (!b->active) {
            b->position = position;
            b->velocity = velocity;
            b->active = true;
            pool->active_count++;
            return true;
        }
    }

    return false;           /* should not get here if active_count is right */
}

void pool_update(BulletPool *pool, float dt)
{
    for (int i = 0; i < pool->capacity; i++) {
        Bullet *b = &pool->items[i];
        if (!b->active) {
            continue;
        }

        b->position.x += b->velocity.x * dt;
        b->position.y += b->velocity.y * dt;

        bool above_top    = b->position.y + BULLET_HEIGHT < HUD_HEIGHT;
        bool below_bottom = b->position.y > SCREEN_HEIGHT;

        if (above_top || below_bottom) {
            pool_remove(pool, i);
        }
    }
}

void pool_remove(BulletPool *pool, int index)
{
    if (index < 0 || index >= pool->capacity) {
        return;             /* bad index, never touch memory outside the array */
    }

    Bullet *b = &pool->items[index];
    if (b->active) {
        b->active = false;
        pool->active_count--;
    }
}

void pool_clear(BulletPool *pool)
{
    for (int i = 0; i < pool->capacity; i++) {
        pool->items[i].active = false;
    }
    pool->active_count = 0;
}

Rectangle bullet_rect(const Bullet *bullet)
{
    Rectangle r = {
        bullet->position.x,
        bullet->position.y,
        BULLET_WIDTH,
        BULLET_HEIGHT
    };
    return r;
}

void pool_draw(const BulletPool *pool, Color color)
{
    for (int i = 0; i < pool->capacity; i++) {
        const Bullet *b = &pool->items[i];
        if (b->active) {
            DrawRectangleRec(bullet_rect(b), color);
        }
    }
}
