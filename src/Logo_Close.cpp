#include "game/logo.h"

extern "C" {
extern Logo *g_Logo;
extern void *g_Sound;
void TexBank_Free(int);
void Sound_StopStream(void *);
}

extern "C" void Logo_Close(void)
{
    if (g_Logo == 0)
        return;
    Sound_StopStream(g_Sound);
    TexBank_Free(0x195);
    g_Logo->done = 1;
    g_Logo = 0;
}
