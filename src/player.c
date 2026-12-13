#include <math.h>
#include "player.h"
#include "bullets.h"

void player_init(Player *player)
{
    player->size.x = PLAYER_WIDTH;
    player->size.y = PLAYER_HEIGHT;
    player->position.x = (SCREEN_WIDTH - PLAYER_WIDTH) * 0.5f;
    player->position.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 30.0f;
    player->speed = PLAYER_SPEED;
    player->lives = PLAYER_START_LIVES;
    player->fire_timer = 0.0f;      /* can shoot right away */
    player->invuln_timer = 0.0f;
}

PlayerInput player_read_input(void)
{
    PlayerInput in;
    in.left  = IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A);
    in.right = IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D);
    in.fire  = IsKeyDown(KEY_SPACE);
    return in;
}

/* Keeps the ship between the left and right walls of the play area. */
static void clamp_to_play_area(Player *player)
{
    float min_x = PLAY_MARGIN_X;
    float max_x = SCREEN_WIDTH - PLAY_MARGIN_X - player->size.x;

    if (player->position.x < min_x) player->position.x = min_x;
    if (player->position.x > max_x) player->position.x = max_x;
}

static void try_fire(Player *player, BulletPool *bullets)
{
    if (player->fire_timer > 0.0f) {
        return;                     /* still cooling down */
    }

    /* bullet starts at the middle of the ship's nose */
    Vector2 pos = {
        player->position.x + player->size.x * 0.5f - BULLET_WIDTH * 0.5f,
        player->position.y - BULLET_HEIGHT
    };
    Vector2 vel = { 0.0f, -PLAYER_BULLET_SPEED };

    /* Cooldown only restarts if a bullet really went out.
       If the pool is full nothing happens and we try again next frame. */
    if (pool_fire(bullets, pos, vel)) {
        player->fire_timer = PLAYER_FIRE_COOLDOWN;
    }
}

void player_update(Player *player, const PlayerInput *input,
                   BulletPool *bullets, float dt)
{
    /* -1, 0 or +1. Holding both keys cancels out. */
    int dir = (input->right ? 1 : 0) - (input->left ? 1 : 0);

    player->position.x += (float)dir * player->speed * dt;
    clamp_to_play_area(player);

    if (player->fire_timer > 0.0f) {
        player->fire_timer -= dt;
    }
    if (player->invuln_timer > 0.0f) {
        player->invuln_timer -= dt;
        if (player->invuln_timer < 0.0f) player->invuln_timer = 0.0f;
    }

    if (input->fire) {
        try_fire(player, bullets);
    }
}

bool player_is_invulnerable(const Player *player)
{
    return player->invuln_timer > 0.0f;
}

void player_draw(const Player *player)
{
    /* While invulnerable, hide the ship on every other blink step. */
    if (player_is_invulnerable(player)) {
        int step = (int)floorf(player->invuln_timer * PLAYER_BLINK_RATE * 2.0f);
        if (step % 2 == 0) {
            return;
        }
    }

    Rectangle body = {
        player->position.x,
        player->position.y,
        player->size.x,
        player->size.y
    };
    DrawRectangleRec(body, (Color){ 120, 160, 255, 255 });

    /* small cannon on top */
    Rectangle cannon = {
        player->position.x + player->size.x * 0.5f - 4.0f,
        player->position.y - 8.0f,
        8.0f,
        8.0f
    };
    DrawRectangleRec(cannon, (Color){ 255, 170, 210, 255 });
}
