#ifndef OSU_PSP_CONFIG_H
#define OSU_PSP_CONFIG_H

typedef struct {
    int analog_deadzone;
    int pointer_sensitivity;
    int catch_speed;
    int effects;
} PspConfig;

void config_defaults(PspConfig *config);

#endif
