#include <pspctrl.h>
#include "input.h"

void input_init(void) {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
}

void input_update(GameState *state) {
    SceCtrlData pad;
    sceCtrlPeekBufferPositive(&pad, 1);
    state->keys = pad.Buttons;
    state->analog_x = pad.Lx;
    state->analog_y = pad.Ly;
}

int input_analog_x(int raw, int deadzone) {
    int v = raw - 128;
    if (v > -deadzone && v < deadzone)
        return 0;
    return v;
}

int input_analog_y(int raw, int deadzone) {
    int v = raw - 128;
    if (v > -deadzone && v < deadzone)
        return 0;
    return v;
}
