#include <stdlib.h>
#include "mania_ruleset.h"

Judgement mania_judge(int delta_ms, double overall_difficulty) {
    int abs_delta = abs(delta_ms);
    (void)overall_difficulty;
    if (abs_delta <= 16)
        return JUDGEMENT_PERFECT;
    if (abs_delta <= 40)
        return JUDGEMENT_GREAT;
    if (abs_delta <= 80)
        return JUDGEMENT_GOOD;
    if (abs_delta <= 130)
        return JUDGEMENT_OK;
    return JUDGEMENT_MISS;
}

int mania_judge_from_hit_object(const Beatmap *beatmap, size_t object_index,
                                int music_time_ms, int lane_pressed) {
    if (!beatmap || object_index >= beatmap->hit_object_count)
        return JUDGEMENT_MISS;
    const HitObject *object = &beatmap->hit_objects[object_index];
    if (!lane_pressed)
        return JUDGEMENT_MISS;
    return mania_judge(music_time_ms - object->time_ms,
                       beatmap->overall_difficulty);
}
