#ifndef OSU_PSP_AUDIO_H
#define OSU_PSP_AUDIO_H

#include <stdint.h>

typedef struct {
    int started;
    uint64_t start_us;
} PspAudio;

int audio_init(PspAudio *audio);
int audio_play(PspAudio *audio, const char *path);
int audio_pause(PspAudio *audio);
int audio_resume(PspAudio *audio);
void audio_stop(PspAudio *audio);
uint64_t audio_position_us(const PspAudio *audio);

#endif
