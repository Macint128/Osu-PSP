#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include "game.h"

PSP_MODULE_INFO("osu_lazer_psp", 0, 0, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
PSP_HEAP_SIZE_KB(-1024);

static int exit_callback(int arg1, int arg2, void *common) {
    (void)arg1;
    (void)arg2;
    (void)common;
    sceKernelExitGame();
    return 0;
}

static int callback_thread(SceSize args, void *argp) {
    (void)args;
    (void)argp;
    int id = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(id);
    sceKernelSleepThreadCB();
    return 0;
}

static int setup_callbacks(void) {
    int id = sceKernelCreateThread("update_thread", callback_thread,
                                   0x11, 0xFA0, 0, 0);
    if (id >= 0)
        sceKernelStartThread(id, 0, NULL);
    return id;
}

int main(void) {
    pspDebugScreenInit();
    setup_callbacks();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    GameState state;
    game_init(&state);
    while (game_step(&state))
        ;

    game_shutdown(&state);
    sceKernelExitGame();
    return 0;
}
