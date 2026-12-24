#include "game/binder_funcs.h"

extern "C" int sceUmdGetDriveStat(void);

int Binder_IsDiscReady(void)
{
    int st = sceUmdGetDriveStat();
    if ((st & 0x20) && !(st & 5))
        return 1;
    return 0;
}
