#include <pspctrl.h>
#include "game.h"
#include "input.h"
#include "renderer.h"

void game_init(GameState *state) {
    state->mode = GAME_MODE_MANIA;
    state->screen = GAME_SCREEN_BOOT;
    state->running = 1;
    state->keys = 0;
    state->analog_x = 128;
    state->analog_y = 128;
    renderer_init();
    input_init();
}

int game_step(GameState *state) {
    input_update(state);

    if (state->screen == GAME_SCREEN_BOOT)
        state->screen = GAME_SCREEN_MENU;

    renderer_clear(0xFF101820);
    renderer_text(16, 2, 0xFFFFFFFF,
                  "osu!lazer PSP - community native client");
    renderer_text(16, 5, 0xFFFFFFFF, "Mode: Mania 4K");
    renderer_text(16, 8, 0xFFBFC7D5,
                  "Cross: menu  Circle: select  Start: exit");

    if (state->keys & PSP_CTRL_CROSS)
        state->screen = GAME_SCREEN_BEATMAP_SELECT;
    if (state->keys & PSP_CTRL_CIRCLE)
        state->screen = GAME_SCREEN_PLAY;
    if (state->keys & PSP_CTRL_START)
        state->running = 0;

    return state->running;
}

void game_shutdown(GameState *state) {
    state->running = 0;
    renderer_shutdown();
}
