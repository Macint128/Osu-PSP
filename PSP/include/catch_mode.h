#ifndef OSU_PSP_CATCH_MODE_H
#define OSU_PSP_CATCH_MODE_H

#include "beatmap.h"

typedef struct {
    int x;
    int y;
    int width;
    int speed;
} CatchPlayer;

void catch_init(CatchPlayer *player);
void catch_update(CatchPlayer *player, int left, int right, float dt);
int catch_collision(const CatchPlayer *player, int object_x, int object_y);

#endif
