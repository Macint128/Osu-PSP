#ifndef OSU_PSP_RENDERER_H
#define OSU_PSP_RENDERER_H

#include "game.h"

void renderer_init(void);
void renderer_shutdown(void);
void renderer_begin(void);
void renderer_end(void);
void renderer_clear(unsigned int colour);
void renderer_text(int x, int y, unsigned int colour, const char *text);
void renderer_rect(int x, int y, int w, int h, unsigned int colour);

#endif
