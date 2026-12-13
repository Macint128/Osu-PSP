#include <pspdebug.h>
#include <pspgu.h>
#include "renderer.h"

void renderer_init(void) {
    pspDebugScreenInit();
}

void renderer_shutdown(void) {
}

void renderer_begin(void) {
    sceGuStart(GU_DIRECT, NULL);
}

void renderer_end(void) {
    sceGuFinish();
    sceGuSync(0, 0);
}

void renderer_clear(unsigned int colour) {
    (void)colour;
    pspDebugScreenClear();
}

void renderer_text(int x, int y, unsigned int colour, const char *text) {
    (void)colour;
    pspDebugScreenSetXY(x, y);
    pspDebugScreenPrintf("%s", text);
}

void renderer_rect(int x, int y, int w, int h, unsigned int colour) {
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    (void)colour;
}
