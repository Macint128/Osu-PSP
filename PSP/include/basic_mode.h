#ifndef OSU_PSP_BASIC_MODE_H
#define OSU_PSP_BASIC_MODE_H

#include "beatmap.h"

typedef struct {
    int x;
    int y;
    int deadzone;
    int sensitivity;
} BasicPointer;

void basic_pointer_init(BasicPointer *pointer);
void basic_pointer_update(BasicPointer *pointer, int analog_x, int analog_y);
int basic_hit_test(const Beatmap *beatmap, size_t hit_object_index,
                   const BasicPointer *pointer);

#endif
