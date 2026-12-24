#include "game/load_screen_funcs.h"

extern "C" {
extern int g_LoadScreen;

void LoadScreen_SetMode(int param_1)
{
    if (g_LoadScreen != 0) {
        if (!(param_1 == 0)) {
            *((unsigned int *)(g_LoadScreen + 0x4c)) = (*((unsigned int *)(g_LoadScreen + 0x4c))) | 1;
            if (param_1 == 2) {
                *((unsigned int *)(g_LoadScreen + 0x4c)) = (*((unsigned int *)(g_LoadScreen + 0x4c))) | 2;
            }
        } else {
            *((unsigned int *)(g_LoadScreen + 0x4c)) = (*((unsigned int *)(g_LoadScreen + 0x4c))) & 0xfffffffd;
            if (param_1) {
            }
            *((unsigned int *)(g_LoadScreen + 0x4c)) = (*((unsigned int *)(g_LoadScreen + 0x4c))) & 0xfffffffe;
        }
        *((unsigned int *)(g_LoadScreen + 0x50)) = 0;
    }
    return;
}
}
