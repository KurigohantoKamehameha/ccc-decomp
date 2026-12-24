#include "game/load_screen_funcs.h"
#include "game/load_screen_globals.h"

extern "C" {

void LoadScreen_SetMode(int param_1)
{
    if ((*(int *)&g_LoadScreen) != 0) {
        if (!(param_1 == 0)) {
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) = (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) | 1;
            if (param_1 == 2) {
                *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) = (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) | 2;
            }
        } else {
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) = (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) & 0xfffffffd;
            if (param_1) {
            }
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) = (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) & 0xfffffffe;
        }
        *((unsigned int *)((*(int *)&g_LoadScreen) + 0x50)) = 0;
    }
    return;
}
}
