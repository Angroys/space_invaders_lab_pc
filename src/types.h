#ifndef TYPES_H
#define TYPES_H

/*
 * types.h - shared data structures for the whole game.
 *
 * Every module (player, enemies, bullets, collisions, states, HUD)
 * includes this file. Change it only after the team agrees, because
 * every struct here is part of someone else's interface too.
 *
 * Function prototypes do NOT live here. Each module keeps its own
 * header (player.h, bullets.h, formation.h, game.h ...).
 */

#include <stdbool.h>
#include "raylib.h"   /* Vector2, Rectangle */

/* ------------------------------------------------------------------ */
/* Window and play area                                               */
/* ------------------------------------------------------------------ */

#define SCREEN_WIDTH        800
#define SCREEN_HEIGHT       600
#define TARGET_FPS          60

#define HUD_HEIGHT          40.0f    /* top strip for score / lives / wave */
#define PLAY_MARGIN_X       20.0f    /* left and right walls of the play area */

/* If any living enemy's bottom edge goes below this line, the player loses. */
#define PLAYER_ZONE_Y       (SCREEN_HEIGHT - 90.0f)

/* ------------------------------------------------------------------ */
/* Player                                                             */
/* ------------------------------------------------------------------ */

#define PLAYER_WIDTH        50.0f
#define PLAYER_HEIGHT       20.0f
#define PLAYER_SPEED        320.0f   /* pixels per second */
#define PLAYER_START_LIVES  3
#define PLAYER_FIRE_COOLDOWN 0.35f   /* seconds between shots */
#define PLAYER_INVULN_TIME  1.5f     /* seconds of invulnerability after a hit */
#define PLAYER_BLINK_RATE   10.0f    /* blinks per second while invulnerable */

/* ------------------------------------------------------------------ */
/* Bullets                                                            */
/* ------------------------------------------------------------------ */

#define PLAYER_BULLET_CAPACITY  8
#define ENEMY_BULLET_CAPACITY   16

#define BULLET_WIDTH        4.0f
#define BULLET_HEIGHT       12.0f
#define PLAYER_BULLET_SPEED 520.0f   /* moves up   (negative y) */
#define ENEMY_BULLET_SPEED  260.0f   /* moves down (positive y) */

/* ------------------------------------------------------------------ */
/* Enemy formation                                                    */
/* ------------------------------------------------------------------ */

#define FORMATION_ROWS      5
#define FORMATION_COLS      11

#define ENEMY_WIDTH         36.0f
#define ENEMY_HEIGHT        24.0f
#define ENEMY_GAP_X         14.0f
#define ENEMY_GAP_Y         14.0f
#define FORMATION_START_Y   (HUD_HEIGHT + 30.0f)
#define FORMATION_DROP      20.0f    /* how far the formation descends at an edge */

/*
 * Difficulty per wave (wave numbers start at 1).
 *   speed    = BASE + (wave - 1) * STEP, never above MAX
 *   interval = BASE - (wave - 1) * STEP, never below MIN
 * These caps are the "documented limits" for the README.
 */
#define FORMATION_SPEED_BASE    40.0f
#define FORMATION_SPEED_STEP    20.0f
#define FORMATION_SPEED_MAX     100.0f

#define ENEMY_FIRE_INTERVAL_BASE 1.20f
#define ENEMY_FIRE_INTERVAL_STEP 0.25f
#define ENEMY_FIRE_INTERVAL_MIN  0.60f

#define MAX_WAVES           3

/* ------------------------------------------------------------------ */
/* Enums                                                              */
/* ------------------------------------------------------------------ */

typedef enum {
    SCREEN_START,       /* title screen, waiting for Enter */
    SCREEN_PLAYING,
    SCREEN_PAUSED,
    SCREEN_WON,         /* cleared wave 3 */
    SCREEN_LOST         /* no lives left, or enemies reached the player zone */
} GameScreen;

typedef enum {
    LOSS_NONE,
    LOSS_NO_LIVES,
    LOSS_INVADED
} LossReason;

/* Row type decides colour and how many points the enemy is worth. */
typedef enum {
    ENEMY_SQUID,        /* top row      - 30 points */
    ENEMY_CRAB,         /* middle rows  - 20 points */
    ENEMY_OCTOPUS       /* bottom rows  - 10 points */
} EnemyType;

/* ------------------------------------------------------------------ */
/* Entities                                                           */
/* ------------------------------------------------------------------ */

typedef struct {
    Vector2 position;       /* top-left corner */
    Vector2 velocity;       /* pixels per second */
    bool    active;         /* false = free slot, can be reused */
} Bullet;

/*
 * Fixed-capacity pool on the heap. Slots are never shifted around:
 * firing finds the first inactive slot, removal just sets active = false.
 * If every slot is busy, firing simply does nothing.
 */
typedef struct {
    Bullet *items;          /* calloc(capacity, sizeof(Bullet)) */
    int     capacity;
    int     active_count;   /* kept in sync with the active flags */
} BulletPool;

typedef struct {
    Vector2 position;       /* top-left corner */
    Vector2 size;
    float   speed;
    int     lives;
    float   fire_timer;     /* counts down to 0, can shoot when <= 0 */
    float   invuln_timer;   /* > 0 means hits are ignored and the ship blinks */
} Player;

typedef struct {
    Vector2   position;     /* top-left corner */
    EnemyType type;
    int       row;
    int       col;
    bool      alive;
} Enemy;

/*
 * The enemy array is malloc'ed when a wave starts and freed when it ends,
 * so a new wave always gets a fresh block.
 * Index of the enemy at (row, col) = row * cols + col.
 */
typedef struct {
    Enemy *enemies;
    int    capacity;        /* rows * cols */
    int    rows;
    int    cols;
    int    alive_count;

    float  speed;           /* horizontal pixels per second for this wave */
    int    direction;       /* +1 = moving right, -1 = moving left */

    /*
     * Guard against descending twice on the same wall: set to true when
     * the formation drops, cleared once no survivor is touching an edge.
     */
    bool   edge_latched;

    float  fire_timer;      /* counts down, an enemy shoots at 0 */
    float  fire_interval;   /* seconds between enemy shots for this wave */
} Formation;

/* ------------------------------------------------------------------ */
/* Whole game                                                         */
/* ------------------------------------------------------------------ */

/*
 * One Game lives on the heap (game_create / game_destroy) and gets passed
 * by pointer everywhere. No globals.
 */
typedef struct {
    GameScreen screen;
    LossReason loss_reason;

    Player     player;
    BulletPool player_bullets;
    BulletPool enemy_bullets;
    Formation  formation;

    int        wave;        /* 1 .. MAX_WAVES */
    int        score;

    bool       quit_requested;
} Game;

#endif /* TYPES_H */
