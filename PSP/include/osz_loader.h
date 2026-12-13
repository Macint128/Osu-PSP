#ifndef OSU_PSP_OSZ_LOADER_H
#define OSU_PSP_OSZ_LOADER_H

#include "beatmap.h"

int osz_loader_load(const char *path, Beatmap *beatmap,
                    char *extract_dir, unsigned int extract_dir_len);

#endif
