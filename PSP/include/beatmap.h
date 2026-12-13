#ifndef OSU_PSP_BEATMAP_H
#define OSU_PSP_BEATMAP_H

#include <stddef.h>

#define BEATMAP_TITLE_LEN 128
#define BEATMAP_ARTIST_LEN 128
#define BEATMAP_MAX_TIMING_POINTS 512
#define BEATMAP_MAX_HIT_OBJECTS 8192

typedef struct {
    int time_ms;
    double beat_length;
    int meter;
    int uninherited;
} TimingPoint;

typedef struct {
    int x;
    int y;
    int time_ms;
    unsigned int type;
    int end_time_ms;
    int column;
} HitObject;

typedef struct {
    char title[BEATMAP_TITLE_LEN];
    char artist[BEATMAP_ARTIST_LEN];
    char audio_filename[128];
    char background[128];
    int mode;
    int circle_size;
    double overall_difficulty;
    double hp_drain;
    double slider_multiplier;
    TimingPoint timing_points[BEATMAP_MAX_TIMING_POINTS];
    size_t timing_point_count;
    HitObject hit_objects[BEATMAP_MAX_HIT_OBJECTS];
    size_t hit_object_count;
} Beatmap;

int beatmap_load(const char *path, Beatmap *beatmap);
void beatmap_free(Beatmap *beatmap);

#endif
