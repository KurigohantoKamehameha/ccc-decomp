#include "game/sound_system_funcs.h"

extern "C" int sceUtilityLoadModule(int);

int SoundSystem_LoadModules(void)
{
    int r = sceUtilityLoadModule(0x300);
    if (r < 0)
        return r;
    r = sceUtilityLoadModule(0x301);
    if (r < 0)
        return r;
    return sceUtilityLoadModule(0x302);
}
