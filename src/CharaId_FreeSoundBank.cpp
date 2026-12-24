#include "game/chara_id_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int CharaId_FreeSoundBank(int arg0)
{
    int ret = 0;
    int r0 = CharaId_GetSoundBank(arg0);
    if (r0 != -1) {
        Sound_FreeBank((Sound *)g_Sound, r0);
        ret = 1;
    }
    return ret;
}
