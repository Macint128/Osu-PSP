#ifndef OSU_PSP_GAME_H
#define OSU_PSP_GAME_H

typedef enum {
    GAME_MODE_MANIA = 0,
    GAME_MODE_BASIC,
    GAME_MODE_CATCH
} GameMode;

typedef enum {
    GAME_SCREEN_BOOT,
    GAME_SCREEN_MENU,
    GAME_SCREEN_BEATMAP_SELECT,
    GAME_SCREEN_PLAY,
    GAME_SCREEN_PAUSE,
    GAME_SCREEN_RESULT,
    GAME_SCREEN_SETTINGS
} GameScreen;

typedef struct {
    GameMode mode;
    GameScreen screen;
    int running;
    int keys;
    int analog_x;
    int analog_y;
} GameState;

void game_init(GameState *state);
int game_step(GameState *state);
void game_shutdown(GameState *state);

#endif
