#ifndef OSU_PSP_INPUT_H
#define OSU_PSP_INPUT_H

#include "game.h"

void input_init(void);
void input_update(GameState *state);
int input_analog_x(int raw, int deadzone);
int input_analog_y(int raw, int deadzone);

#endif
