#include "game/addr.h"
#include "game/at3_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_system_funcs.h"

extern "C" {
extern int sceUtilityLoadModule(int);
extern int sceUtilityUnloadModule(int);
}

enum {
    AV_CODEC_MODULE = 0x300,
    AV_SAS_MODULE = 0x301,
    AV_ATRAC_MODULE = 0x302
};

int SoundSystem_Init(void)
{
    if (SoundSystem_LoadModules() < 0)
        return -1;
    if (sceWaveInit() < 0)
        return -1;
    if (SeVoice_Init() < 0)
        return -1;
    int result = At3_Init();
    if (result < 0)
        return -1;
    return result;
}

int SoundSystem_Shutdown(Addr arg0)
{
    int result;

    result = At3_Shutdown();
    if (result < 0) {
        return -1;
    }
    result = SeVoice_Shutdown();
    if (result < 0) {
        return -1;
    }
    result = sceWaveExit();
    if (result < 0) {
        return -1;
    }
    result = SoundSystem_UnloadModules();
    if (result < 0) {
        return -1;
    }
    return result;
}

int SoundSystem_LoadModules(void)
{
    int result = sceUtilityLoadModule(AV_CODEC_MODULE);
    if (result < 0)
        return result;
    result = sceUtilityLoadModule(AV_SAS_MODULE);
    if (result < 0)
        return result;
    return sceUtilityLoadModule(AV_ATRAC_MODULE);
}

int SoundSystem_UnloadModules(void)
{
    int result = sceUtilityUnloadModule(AV_ATRAC_MODULE);
    if (result < 0)
        return result;
    result = sceUtilityUnloadModule(AV_CODEC_MODULE);
    if (result < 0)
        return result;
    return sceUtilityUnloadModule(AV_SAS_MODULE);
}
