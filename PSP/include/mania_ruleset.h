#ifndef OSU_PSP_MANIA_RULESET_H
#define OSU_PSP_MANIA_RULESET_H

#include "beatmap.h"

typedef enum {
    JUDGEMENT_MISS = 0,
    JUDGEMENT_OK,
    JUDGEMENT_GOOD,
    JUDGEMENT_GREAT,
    JUDGEMENT_PERFECT
} Judgement;

Judgement mania_judge(int delta_ms, double overall_difficulty);
int mania_judge_from_hit_object(const Beatmap *beatmap, size_t object_index,
                                int music_time_ms, int lane_pressed);

#endif
