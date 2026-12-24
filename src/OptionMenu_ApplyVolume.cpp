#include "game/option_menu_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

struct S1 {
    char pad0[0x8];
    int bgmVolume;
    int voiceVolume;
};

void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig)
{
    int p0 = (int)optionMenu;
    S1 *p1 = (S1 *)saveConfig;
    Sound_SetBgmLevel((Sound *)g_Sound, ((p1->bgmVolume & 0xFF) & 0xFF));
    Sound_SetVoiceLevel((Sound *)g_Sound, ((p1->voiceVolume & 0xFF) & 0xFF));
}
