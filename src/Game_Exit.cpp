#include "game/file_task_funcs.h"
#include "game/game_funcs.h"
#include "game/libc_funcs.h"
#include "game/sound_funcs.h"
#include "game/game_globals.h"
#include "game/sound_globals.h"

extern "C" {
int sceKernelDelayThread(int);
int sceKernelExitGame(void);

int Game_Exit(void)
{
    if (g_GameRunning) {
        if (g_Sound)
            Sound_SilenceStreams((Sound *)g_Sound);
        if (Sound_IsStreamPlaying((Sound *)g_Sound, 0) || Sound_IsStreamPlaying((Sound *)g_Sound, 1)) {
            while (Sound_IsStreamPlaying((Sound *)g_Sound, 0) || Sound_IsStreamPlaying((Sound *)g_Sound, 1))
                sceKernelDelayThread(10000);
        }
        FileTask_CloseLoader();
        criFs_FinalizeLibrary();
    }
    sceKernelExitGame();
    return 0;
}
}
