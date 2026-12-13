#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "beatmap.h"
#include "osu_parser.h"
#include "mania_ruleset.h"
#include "basic_mode.h"
#include "catch_mode.h"

static void test_parser(void) {
    Beatmap beatmap;
    memset(&beatmap, 0, sizeof(beatmap));
    assert(osu_parser_load("fixture.osu", &beatmap) == 0);
    assert(beatmap.mode == 3);
    assert(beatmap.circle_size == 4);
    assert(beatmap.timing_point_count == 2);
    assert(beatmap.hit_object_count == 3);
    assert(beatmap.hit_objects[2].end_time_ms == 4500);
    assert(beatmap.hit_objects[2].column == 3);
}

static void test_judgements(void) {
    assert(mania_judge(10, 8.0) == JUDGEMENT_PERFECT);
    assert(mania_judge(50, 8.0) == JUDGEMENT_GOOD);
    assert(mania_judge(500, 8.0) == JUDGEMENT_MISS);
}

static void test_basic_pointer(void) {
    BasicPointer pointer;
    basic_pointer_init(&pointer);
    for (int i = 0; i < 100; ++i)
        basic_pointer_update(&pointer, -128, -128);
    assert(pointer.x == 0);
    assert(pointer.y == 0);
}

static void test_catch(void) {
    CatchPlayer player;
    catch_init(&player);
    catch_update(&player, 1, 0, 1.0f);
    assert(player.x == 60);
    catch_update(&player, 1, 1, 1.0f);
    assert(player.x == 60);
    assert(catch_collision(&player, 60, 238) == 1);
}

int main(void) {
    test_parser();
    test_judgements();
    test_basic_pointer();
    test_catch();
    puts("PSP core tests: OK");
    return 0;
}
