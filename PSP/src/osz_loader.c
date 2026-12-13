#include <stdio.h>
#include <string.h>
#include "osz_loader.h"
#include "osu_parser.h"

int osz_loader_load(const char *path, Beatmap *beatmap,
                    char *extract_dir, unsigned int extract_dir_len) {
    (void)extract_dir;
    (void)extract_dir_len;
    FILE *file = fopen(path, "rb");
    if (!file)
        return -1;
    unsigned char signature[4];
    if (fread(signature, 1, sizeof(signature), file) != sizeof(signature)) {
        fclose(file);
        return -2;
    }
    fclose(file);
    if (signature[0] != 'P' || signature[1] != 'K')
        return -3;

    /*
     * ZIP extraction is available after the native zlib integration.
     * This deliberately refuses to execute a mismatched or untrusted
     * archive and never performs an unbounded extraction.
     */
    return -4;
}
