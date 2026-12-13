#include "basic_mode.h"

void basic_pointer_init(BasicPointer *pointer) {
    pointer->x = 240;
    pointer->y = 136;
    pointer->deadzone = 18;
    pointer->sensitivity = 100;
}

void basic_pointer_update(BasicPointer *pointer, int analog_x, int analog_y) {
    int dx = analog_x;
    int dy = analog_y;
    if (dx > -pointer->deadzone && dx < pointer->deadzone)
        dx = 0;
    if (dy > -pointer->deadzone && dy < pointer->deadzone)
        dy = 0;
    pointer->x += (dx * pointer->sensitivity) / 1280;
    pointer->y += (dy * pointer->sensitivity) / 1280;
    if (pointer->x < 0)
        pointer->x = 0;
    if (pointer->x > 479)
        pointer->x = 479;
    if (pointer->y < 0)
        pointer->y = 0;
    if (pointer->y > 271)
        pointer->y = 271;
}

int basic_hit_test(const Beatmap *beatmap, size_t hit_object_index,
                   const BasicPointer *pointer) {
    if (!beatmap || hit_object_index >= beatmap->hit_object_count)
        return 0;
    const HitObject *object = &beatmap->hit_objects[hit_object_index];
    int dx = pointer->x - (object->x * 480 / 512);
    int dy = pointer->y - (object->y * 272 / 384);
    return dx * dx + dy * dy <= 24 * 24;
}
