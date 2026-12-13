#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "osu_parser.h"

#define MAX_LINE 512
#define MAX_FILE_SIZE (8 * 1024 * 1024)

static void trim(char *text) {
    char *end;
    while (*text && isspace((unsigned char)*text))
        memmove(text, text + 1, strlen(text));
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1]))
        *--end = '\0';
}

static void copy_field(char *dst, size_t dst_size, const char *src) {
    size_t len = strlen(src);
    if (len >= dst_size)
        len = dst_size - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

int osu_parser_load(const char *path, Beatmap *beatmap) {
    if (!path || !beatmap)
        return -1;

    FILE *file = fopen(path, "rb");
    if (!file)
        return -2;
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -3;
    }
    long size = ftell(file);
    if (size <= 0 || size > MAX_FILE_SIZE) {
        fclose(file);
        return -4;
    }
    rewind(file);

    char section[32] = "";
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file)) {
        trim(line);
        if (!line[0] || line[0] == ';' ||
            (line[0] == '/' && line[1] == '/'))
            continue;
        if (line[0] == '[') {
            char *end = strrchr(line, ']');
            if (end) {
                *end = '\0';
                copy_field(section, sizeof(section), line + 1);
            }
            continue;
        }

        char *colon = strchr(line, ':');
        if (strcmp(section, "General") == 0 && colon) {
            *colon = '\0';
            char *key = line;
            char *value = colon + 1;
            trim(key);
            trim(value);
            if (strcmp(key, "Mode") == 0)
                beatmap->mode = atoi(value);
            else if (strcmp(key, "AudioFilename") == 0)
                copy_field(beatmap->audio_filename,
                           sizeof(beatmap->audio_filename), value);
        } else if (strcmp(section, "Metadata") == 0 && colon) {
            *colon = '\0';
            char *key = line;
            char *value = colon + 1;
            trim(key);
            trim(value);
            if (strcmp(key, "Title") == 0)
                copy_field(beatmap->title, sizeof(beatmap->title), value);
            else if (strcmp(key, "Artist") == 0)
                copy_field(beatmap->artist, sizeof(beatmap->artist), value);
        } else if (strcmp(section, "Difficulty") == 0 && colon) {
            *colon = '\0';
            char *key = line;
            char *value = colon + 1;
            trim(key);
            trim(value);
            if (strcmp(key, "CircleSize") == 0)
                beatmap->circle_size = atoi(value);
            else if (strcmp(key, "OverallDifficulty") == 0)
                beatmap->overall_difficulty = strtod(value, NULL);
            else if (strcmp(key, "HPDrainRate") == 0)
                beatmap->hp_drain = strtod(value, NULL);
            else if (strcmp(key, "SliderMultiplier") == 0)
                beatmap->slider_multiplier = strtod(value, NULL);
        } else if (strcmp(section, "Events") == 0) {
            char type[16] = "";
            char first[128] = "";
            if (sscanf(line, "%15[^,],%127[^,]", type, first) >= 2 &&
                strcmp(type, "0") == 0) {
                char *quote = strchr(first, '"');
                if (quote) {
                    quote++;
                    char *end = strchr(quote, '"');
                    if (end)
                        *end = '\0';
                    copy_field(beatmap->background,
                               sizeof(beatmap->background), quote);
                }
            }
        } else if (strcmp(section, "TimingPoints") == 0) {
            int time_ms, meter = 4, uninherited = 1;
            double beat_length = 0;
            int parsed = sscanf(line, "%d,%lf,%d,%*d,%*d,%*d,%d",
                                &time_ms, &beat_length, &meter,
                                &uninherited);
            if (parsed >= 2 &&
                beatmap->timing_point_count < BEATMAP_MAX_TIMING_POINTS) {
                TimingPoint *point =
                    &beatmap->timing_points[beatmap->timing_point_count++];
                point->time_ms = time_ms;
                point->beat_length = beat_length;
                point->meter = meter;
                point->uninherited = uninherited;
            }
        } else if (strcmp(section, "HitObjects") == 0) {
            int x, y, time_ms, type, extra = 0;
            int parsed = sscanf(line, "%d,%d,%d,%d,%*d,%d",
                                &x, &y, &time_ms, &type, &extra);
            if (parsed < 5 && (type & 128)) {
                char *colon = strchr(line, ':');
                if (colon)
                    extra = atoi(colon + 1);
                parsed = 5;
            }
            if (parsed >= 4 &&
                beatmap->hit_object_count < BEATMAP_MAX_HIT_OBJECTS) {
                HitObject *object =
                    &beatmap->hit_objects[beatmap->hit_object_count++];
                object->x = x;
                object->y = y;
                object->time_ms = time_ms;
                object->type = (unsigned int)type;
                object->end_time_ms = (type & 128) ? extra : time_ms;
                int keys = beatmap->circle_size;
                if (keys < 4)
                    keys = 4;
                if (keys > 10)
                    keys = 10;
                object->column = (keys > 0) ? (x * keys) / 512 : 0;
                if (object->column >= keys)
                    object->column = keys - 1;
            }
        }
    }

    fclose(file);
    return beatmap->mode == 3 || beatmap->circle_size > 0 ? 0 : 1;
}
