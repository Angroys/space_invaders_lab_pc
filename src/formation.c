#include "formation.h"

#include <stdlib.h>
#include <math.h>

#include "raylib.h"

static EnemyType row_type(int row) {
    if (row == 0) return ENEMY_SQUID;
    if (row <= 2) return ENEMY_CRAB;
    return ENEMY_OCTOPUS;
}

static Color type_color(EnemyType t) {
    switch (t) {
        case ENEMY_SQUID:   return (Color){ 220, 80,  120, 255 };
        case ENEMY_CRAB:    return (Color){ 120, 200, 240, 255 };
        case ENEMY_OCTOPUS: return (Color){ 160, 240, 140, 255 };
    }
    return WHITE;
}

static float wave_speed(int wave) {
    float s = FORMATION_SPEED_BASE + (wave - 1) * FORMATION_SPEED_STEP;
    if (s > FORMATION_SPEED_MAX) s = FORMATION_SPEED_MAX;
    return s;
}

static float wave_fire_interval(int wave) {
    float t = ENEMY_FIRE_INTERVAL_BASE - (wave - 1) * ENEMY_FIRE_INTERVAL_STEP;
    if (t < ENEMY_FIRE_INTERVAL_MIN) t = ENEMY_FIRE_INTERVAL_MIN;
    return t;
}

static float formation_total_width(void) {
    return FORMATION_COLS * ENEMY_WIDTH + (FORMATION_COLS - 1) * ENEMY_GAP_X;
}

bool formation_start_wave(Formation *f, int wave) {
    if (f->enemies) {
        free(f->enemies);
        f->enemies = NULL;
    }

    int capacity = FORMATION_ROWS * FORMATION_COLS;
    f->enemies = (Enemy *)calloc((size_t)capacity, sizeof(Enemy));
    if (!f->enemies) {
        f->capacity = 0;
        f->rows = 0;
        f->cols = 0;
        f->alive_count = 0;
        return false;
    }

    f->capacity = capacity;
    f->rows = FORMATION_ROWS;
    f->cols = FORMATION_COLS;
    f->alive_count = capacity;

    f->speed = wave_speed(wave);
    f->direction = +1;
    f->edge_latched = false;

    f->fire_interval = wave_fire_interval(wave);
    f->fire_timer = f->fire_interval;

    float grid_w = formation_total_width();
    float start_x = (SCREEN_WIDTH - grid_w) * 0.5f;

    for (int row = 0; row < f->rows; ++row) {
        for (int col = 0; col < f->cols; ++col) {
            Enemy *e = &f->enemies[row * f->cols + col];
            e->position.x = start_x + col * (ENEMY_WIDTH + ENEMY_GAP_X);
            e->position.y = FORMATION_START_Y + row * (ENEMY_HEIGHT + ENEMY_GAP_Y);
            e->type = row_type(row);
            e->row = row;
            e->col = col;
            e->alive = true;
        }
    }

    return true;
}

void formation_destroy(Formation *f) {
    if (!f) return;
    free(f->enemies);
    f->enemies = NULL;
    f->capacity = 0;
    f->rows = 0;
    f->cols = 0;
    f->alive_count = 0;
}

static bool pool_fire(BulletPool *pool, Vector2 pos, Vector2 vel) {
    if (!pool || !pool->items) return false;
    for (int i = 0; i < pool->capacity; ++i) {
        if (!pool->items[i].active) {
            pool->items[i].position = pos;
            pool->items[i].velocity = vel;
            pool->items[i].active = true;
            pool->active_count++;
            return true;
        }
    }
    return false;
}

static int pick_shooter(const Formation *f) {
    /* Bottom-most alive enemy per column is a candidate. */
    int candidates[FORMATION_COLS];
    int n = 0;
    for (int col = 0; col < f->cols; ++col) {
        for (int row = f->rows - 1; row >= 0; --row) {
            int idx = row * f->cols + col;
            if (f->enemies[idx].alive) {
                candidates[n++] = idx;
                break;
            }
        }
    }
    if (n == 0) return -1;
    return candidates[GetRandomValue(0, n - 1)];
}

bool formation_update(Formation *f, BulletPool *enemy_bullets, float dt) {
    if (!f || !f->enemies || f->alive_count <= 0) return false;

    float dx = f->speed * (float)f->direction * dt;

    float left   = SCREEN_WIDTH;
    float right  = 0.0f;
    float bottom = 0.0f;
    bool any_alive = false;

    for (int i = 0; i < f->capacity; ++i) {
        Enemy *e = &f->enemies[i];
        if (!e->alive) continue;
        e->position.x += dx;
        if (e->position.x < left)                     left   = e->position.x;
        if (e->position.x + ENEMY_WIDTH > right)      right  = e->position.x + ENEMY_WIDTH;
        if (e->position.y + ENEMY_HEIGHT > bottom)    bottom = e->position.y + ENEMY_HEIGHT;
        any_alive = true;
    }

    if (!any_alive) return false;

    bool touching_edge = (left <= PLAY_MARGIN_X) || (right >= SCREEN_WIDTH - PLAY_MARGIN_X);

    if (touching_edge && !f->edge_latched) {
        f->direction = -f->direction;
        f->edge_latched = true;
        for (int i = 0; i < f->capacity; ++i) {
            if (f->enemies[i].alive) {
                f->enemies[i].position.y += FORMATION_DROP;
                if (f->enemies[i].position.y + ENEMY_HEIGHT > bottom) {
                    bottom = f->enemies[i].position.y + ENEMY_HEIGHT;
                }
            }
        }
    } else if (!touching_edge) {
        f->edge_latched = false;
    }

    f->fire_timer -= dt;
    if (f->fire_timer <= 0.0f) {
        int idx = pick_shooter(f);
        if (idx >= 0) {
            Enemy *e = &f->enemies[idx];
            Vector2 pos = {
                e->position.x + ENEMY_WIDTH * 0.5f - BULLET_WIDTH * 0.5f,
                e->position.y + ENEMY_HEIGHT
            };
            Vector2 vel = { 0.0f, ENEMY_BULLET_SPEED };
            pool_fire(enemy_bullets, pos, vel);
        }
        f->fire_timer = f->fire_interval;
    }

    return bottom >= PLAYER_ZONE_Y;
}

void formation_draw(const Formation *f) {
    if (!f || !f->enemies) return;
    for (int i = 0; i < f->capacity; ++i) {
        const Enemy *e = &f->enemies[i];
        if (!e->alive) continue;
        Rectangle r = { e->position.x, e->position.y, ENEMY_WIDTH, ENEMY_HEIGHT };
        DrawRectangleRec(r, type_color(e->type));
        DrawRectangleLinesEx(r, 1.0f, BLACK);
    }
}

void formation_kill(Formation *f, int index) {
    if (!f || !f->enemies) return;
    if (index < 0 || index >= f->capacity) return;
    if (!f->enemies[index].alive) return;
    f->enemies[index].alive = false;
    f->alive_count--;
    if (f->alive_count < 0) f->alive_count = 0;
}

bool formation_cleared(const Formation *f) {
    return f && f->alive_count <= 0;
}

int enemy_points(EnemyType type) {
    switch (type) {
        case ENEMY_SQUID:   return 30;
        case ENEMY_CRAB:    return 20;
        case ENEMY_OCTOPUS: return 10;
    }
    return 0;
}
