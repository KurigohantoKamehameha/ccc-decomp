#include "game/sound_system_funcs.h"

extern "C" int sceUtilityUnloadModule(int);

int SoundSystem_UnloadModules(void)
{
    int r = sceUtilityUnloadModule(0x302);
    if (r < 0)
        return r;
    r = sceUtilityUnloadModule(0x300);
    if (r < 0)
        return r;
    return sceUtilityUnloadModule(0x301);
}
