#include "game/save.h"
#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"

extern "C" {

void Shop_PlayCharacterVoice(Shop *shop)
{
    int id = 0x2A61;
    int z = 0;
    if (g_Save.servantId == CHARA_GILGAMESH)
        id = 0x2A62;
    Sound_PlayVoice((SoundView *)g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
}
}
