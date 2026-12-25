#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_funcs.h"
#include "game/se_voice_globals.h"
#include "game/sound_bank_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/sound_system_funcs.h"
#include "game/stl.h"

inline unsigned char BaseVolume(struct Sound *sound, int ch)
{
    return ch == 0 ? sound->bgmVolume : sound->seVolume;
}

void Sound_ApplyStreamVolume(Sound *sound, int channel, int volume)
{
    if (Sound_IsStreamPlaying(sound, channel)) {
        At3_SetVolume(channel, (int)((float)volume * ((float)BaseVolume(sound, channel) / 10.0f)));
        sound->channels[channel].volume = (int)((float)volume * 0.25f);
    }
}
