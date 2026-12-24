#include "game/save.h"
#include "game/npc_pack_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char s_pack_chara_pack_man0_pak[1], s_pack_chara_pack_wma0_pak[1], s_pack_chara_pack_man1_pak[1],
    s_pack_chara_pack_wma1_pak[1], s_pack_chara_pack_man2_pak[1], s_pack_chara_pack_wma2_pak[1],
    s_pack_chara_pack_man3_pak[1], s_pack_chara_pack_wma3_pak[1];

void NpcPack_Release(void)
{
    Save *s = &g_Save;
    char *p = 0;
    switch (s->playerOutfit) {
    case 0:
        if (!s->playerId)
            p = s_pack_chara_pack_man0_pak;
        else if (s->playerId == 1)
            p = s_pack_chara_pack_wma0_pak;
        break;
    case 1:
        if (!s->playerId)
            p = s_pack_chara_pack_man1_pak;
        else if (s->playerId == 1)
            p = s_pack_chara_pack_wma1_pak;
        break;
    case 2:
        if (!s->playerId)
            p = s_pack_chara_pack_man2_pak;
        else if (s->playerId == 1)
            p = s_pack_chara_pack_wma2_pak;
        break;
    case 3:
        if (!s->playerId)
            p = s_pack_chara_pack_man3_pak;
        else if (s->playerId == 1)
            p = s_pack_chara_pack_wma3_pak;
        break;
    }
    if (p) {
        Pak_ReleaseByName((int)p);
        Pak_Release((int)p);
    }
}
}
