#include "game/save.h"
#include "game/shop.h"
#include "game/flag_funcs.h"
#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"
#include "game/story_flags.h"

extern "C" {

void Shop_PlayFirstVoice(Shop *menu)
{
    int voice = -1;
    switch (menu->shopkeeper) {
    case 1:
        if (!Flag_Get(FLAG_SHOPKEEPER1_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER1_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A51 : 0x2A49;
        }
        break;
    case 2:
        if (!Flag_Get(FLAG_SHOPKEEPER2_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER2_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A52 : 0x2A4A;
        }
        break;
    case 3:
        if (!Flag_Get(FLAG_SHOPKEEPER3_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER3_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A53 : 0x2A4B;
        }
        break;
    case 4:
        if (!Flag_Get(FLAG_SHOPKEEPER4_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER4_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A54 : 0x2A4C;
        }
        break;
    case 5:
        if (!Flag_Get(FLAG_SHOPKEEPER5_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER5_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A55 : 0x2A4D;
        }
        break;
    case 6:
        if (!Flag_Get(FLAG_SHOPKEEPER6_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER6_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A56 : (g_Save.playerId == 0 ? 0x2A4E : 0x2A4F);
        }
        break;
    case 7:
        if (!Flag_Get(0x58B))
            return;
        if (!Flag_Get(FLAG_SHOPKEEPER7_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER7_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A57 : 0x2A50;
        }
        break;
    }
    if (voice < 0) {
        voice = 0x2A58;
        Flag_Set(FLAG_SHOPKEEPER1_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER2_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER3_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER4_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER5_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER6_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER7_GREETED, 0);
    }
    int delay = 0;
    Sound_PlayVoice((SoundView *)g_Sound, (int)((char *)voice), 1, delay, 0, 127);
}
}
