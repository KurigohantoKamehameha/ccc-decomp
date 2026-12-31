#include "game/addr.h"
#include "game/unsized.h"
#include "game/npc_pack_funcs.h"
#include "game/pak_funcs.h"
#include "game/player_funcs.h"
#include "game/save.h"

extern "C" {
extern char s_pack_chara_pack_man0_pak[UNSIZED], s_pack_chara_pack_wma0_pak[UNSIZED],
    s_pack_chara_pack_man1_pak[UNSIZED], s_pack_chara_pack_wma1_pak[UNSIZED], s_pack_chara_pack_man2_pak[UNSIZED],
    s_pack_chara_pack_wma2_pak[UNSIZED], s_pack_chara_pack_man3_pak[UNSIZED], s_pack_chara_pack_wma3_pak[UNSIZED],
    s_pack_chara_pack_man0[UNSIZED], s_pack_chara_pack_wma0[UNSIZED], s_pack_chara_pack_man1[UNSIZED],
    s_pack_chara_pack_wma1[UNSIZED], s_pack_chara_pack_man2[UNSIZED], s_pack_chara_pack_wma2[UNSIZED],
    s_pack_chara_pack_man3[UNSIZED], s_pack_chara_pack_wma3[UNSIZED];
}

void NpcPack_Release(void)
{
    Save *save = &g_Save;
    char *path = 0;
    switch (save->playerOutfit) {
    case 0:
        if (!save->playerId)
            path = s_pack_chara_pack_man0_pak;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma0_pak;
        break;
    case 1:
        if (!save->playerId)
            path = s_pack_chara_pack_man1_pak;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma1_pak;
        break;
    case 2:
        if (!save->playerId)
            path = s_pack_chara_pack_man2_pak;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma2_pak;
        break;
    case 3:
        if (!save->playerId)
            path = s_pack_chara_pack_man3_pak;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma3_pak;
        break;
    }
    if (path) {
        Pak_ReleaseByName((Addr)path);
        Pak_Release((Addr)path);
    }
}

int NpcPack_Request(int outfit)
{
    Save *save = &g_Save;
    if (save->playerOutfit == outfit)
        return 0;
    Player_ReleaseModel();
    NpcPack_Release();
    char *path = 0;
    switch (outfit) {
    case 0:
        if (!save->playerId)
            path = s_pack_chara_pack_man0;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma0;
        break;
    case 1:
        if (!save->playerId)
            path = s_pack_chara_pack_man1;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma1;
        break;
    case 2:
        if (!save->playerId)
            path = s_pack_chara_pack_man2;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma2;
        break;
    case 3:
        if (!save->playerId)
            path = s_pack_chara_pack_man3;
        else if (save->playerId == 1)
            path = s_pack_chara_pack_wma3;
        break;
    }
    if (path) {
        Pak_Request(path, 0, -1, 0, 0);
        return 1;
    }
    return 0;
}
