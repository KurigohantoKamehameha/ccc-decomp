#include "game/chara_id_funcs.h"
#include "game/sound_funcs.h"

extern "C" int g_Sound;

int CharaId_LoadSoundBank(int arg0)
{
    int ret = 0;
    int r0 = CharaId_GetSoundBank(arg0);
    if (r0 != -1) {
        Sound_LoadBank((Sound *)g_Sound, r0);
        ret = 1;
    }
    return ret;
}
