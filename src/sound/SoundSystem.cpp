#include "game/at3_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_system_funcs.h"

extern "C" {
extern int sceUtilityLoadModule(int);
extern int sceUtilityUnloadModule(int);
}

int SoundSystem_Init(void)
{
    if (SoundSystem_LoadModules() < 0)
        return -1;
    if (sceWaveInit() < 0)
        return -1;
    if (SeVoice_Init() < 0)
        return -1;
    int r = At3_Init();
    if (r < 0)
        return -1;
    return r;
}

int SoundSystem_Shutdown(int arg0)
{
    int iVar1;

    iVar1 = At3_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SeVoice_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = sceWaveExit();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SoundSystem_UnloadModules();
    if (iVar1 < 0) {
        return -1;
    }
    return iVar1;
}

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
