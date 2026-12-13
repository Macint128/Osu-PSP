#include <psptypes.h>
#include <psprtc.h>
#include "timing.h"

uint64_t timing_now_us(void) {
    u64 tick = 0;
    sceRtcGetCurrentTick(&tick);
    u32 scale = sceRtcGetTickResolution();
    return (uint64_t)((tick * 1000000ULL) / (scale ? scale : 1));
}

double timing_now_seconds(void) {
    return (double)timing_now_us() / 1000000.0;
}
