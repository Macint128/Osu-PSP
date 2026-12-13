#include "catch_mode.h"

void catch_init(CatchPlayer *player) {
    player->x = 240;
    player->y = 238;
    player->width = 48;
    player->speed = 180;
}

void catch_update(CatchPlayer *player, int left, int right, float dt) {
    if (left && right)
        return;
    if (left)
        player->x -= (int)(player->speed * dt);
    if (right)
        player->x += (int)(player->speed * dt);
    if (player->x - player->width / 2 < 0)
        player->x = player->width / 2;
    if (player->x + player->width / 2 >= 480)
        player->x = 479 - player->width / 2;
}

int catch_collision(const CatchPlayer *player, int object_x, int object_y) {
    int left = player->x - player->width / 2;
    int right = player->x + player->width / 2;
    int top = player->y - 12;
    int bottom = player->y + 12;
    return object_x >= left && object_x <= right &&
           object_y >= top && object_y <= bottom;
}
