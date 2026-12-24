#include "game/at3_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_system_funcs.h"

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
