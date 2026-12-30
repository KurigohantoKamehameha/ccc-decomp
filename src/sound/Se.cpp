#include "game/se_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_effect.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/sound.h"

extern "C" {
extern SoundEffect g_SeTable[];
}

int Se_Play(int se)
{
    if (se < 0)
        return 0;
    return Sound_PlaySe(
        (Sound *)g_Sound, g_SeTable[se].bank, g_SeTable[se].program, g_SeTable[se].tone, 1, 0, FULL_VOLUME, CENTER_PAN);
}

int Se_IsPlaying(int id)
{
    return SeVoice_IsPlaying(id);
}
