#include <stdio.h>
#include <string.h>
#include "beatmap.h"
#include "osu_parser.h"
#include "osz_loader.h"

void beatmap_free(Beatmap *beatmap) {
    (void)beatmap;
}

int beatmap_load(const char *path, Beatmap *beatmap) {
    if (!path || !beatmap)
        return -1;
    memset(beatmap, 0, sizeof(*beatmap));
    size_t path_len = strlen(path);
    if (path_len >= 4 &&
        (path[path_len - 4] == '.') &&
        (path[path_len - 3] == 'o' || path[path_len - 3] == 'O') &&
        (path[path_len - 2] == 's' || path[path_len - 2] == 'S') &&
        (path[path_len - 1] == 'u' || path[path_len - 1] == 'U'))
        return osu_parser_load(path, beatmap);
    if (path_len >= 4 &&
        (path[path_len - 4] == '.') &&
        (path[path_len - 3] == 'o' || path[path_len - 3] == 'O') &&
        (path[path_len - 2] == 's' || path[path_len - 2] == 'S') &&
        (path[path_len - 1] == 'z' || path[path_len - 1] == 'Z')) {
        char temp_dir[128] = "ms0:/PSP/GAME/OSU_PSP/cache";
        return osz_loader_load(path, beatmap, temp_dir, sizeof(temp_dir));
    }
    return -2;
}
