#include "config.h"

void config_defaults(PspConfig *config) {
    config->analog_deadzone = 18;
    config->pointer_sensitivity = 100;
    config->catch_speed = 180;
    config->effects = 1;
}
