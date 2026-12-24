#include "game/at3_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_system_funcs.h"

extern "C" {
int SoundSystem_Shutdown(int arg0, int arg1, int arg2, int arg3)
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
}
