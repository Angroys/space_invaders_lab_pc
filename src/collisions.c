#include "collisions.h"
#include "bullets.h"
#include "formation.h"
#include "player.h"

void check_player_bullets(Game *game)
{
    BulletPool *bullets = &game->player_bullets;
    Formation *formation = &game->formation;

    /* Active bullets can be anywhere in the pool, even after empty slots. */
    for (int i = 0; i < bullets->capacity; i++) {
        Bullet *bullet = &bullets->items[i];
        if (!bullet->active) {
            continue;
        }

        /* Reuse the same bullet rectangle for every enemy in this frame. */
        Rectangle shot = bullet_rect(bullet);

        for (int j = 0; j < formation->capacity; j++) {
            Enemy *enemy = &formation->enemies[j];
            /* Skip enemies already killed by another shot this frame. */
            if (!enemy->alive) {
                continue;
            }

            Rectangle target = {
                enemy->position.x, enemy->position.y,
                ENEMY_WIDTH, ENEMY_HEIGHT
            };

            if (CheckCollisionRecs(shot, target)) {
                game->score += enemy_points(enemy->type);
                /* These helpers also update the enemy and bullet counts. */
                formation_kill(formation, j);
                pool_remove(bullets, i);
                break;  /* One shot can only hit one enemy. */
            }
        }
    }
}

void check_enemy_bullets(Game *game)
{
    BulletPool *bullets = &game->enemy_bullets;
    Player *player = &game->player;

    /* Use the same position and size as the body drawn in player_draw. */
    Rectangle ship = {
        player->position.x, player->position.y,
        player->size.x, player->size.y
    };

    for (int i = 0; i < bullets->capacity; i++) {
        Bullet *bullet = &bullets->items[i];
        if (!bullet->active) {
            continue;
        }

        if (CheckCollisionRecs(bullet_rect(bullet), ship)) {
            /* A hit consumes the bullet even while the ship is blinking. */
            pool_remove(bullets, i);

            /* Only the first hit starts the timer. Later hits cannot extend it.
               player_update counts down the timer and player_draw shows the blink. */
            if (player->lives > 0 && !player_is_invulnerable(player)) {
                player->lives--;
                player->invuln_timer = PLAYER_INVULN_TIME;
            }
        }
    }
}
