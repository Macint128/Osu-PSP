#include <pspaudio.h>
#include "audio.h"
#include "timing.h"

int audio_init(PspAudio *audio) {
    if (!audio)
        return -1;
    audio->started = 0;
    audio->start_us = 0;
    return 0;
}

int audio_play(PspAudio *audio, const char *path) {
    (void)path;
    if (!audio)
        return -1;
    audio->start_us = timing_now_us();
    audio->started = 1;
    return 0;
}

int audio_pause(PspAudio *audio) {
    if (!audio)
        return -1;
    audio->started = 0;
    return 0;
}

int audio_resume(PspAudio *audio) {
    if (!audio)
        return -1;
    audio->start_us = timing_now_us();
    audio->started = 1;
    return 0;
}

void audio_stop(PspAudio *audio) {
    if (audio)
        audio->started = 0;
}

uint64_t audio_position_us(const PspAudio *audio) {
    if (!audio || !audio->started)
        return 0;
    uint64_t now = timing_now_us();
    return now >= audio->start_us ? now - audio->start_us : 0;
}
