#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    char pad[8];
    int choice, phase;
} Save;
extern Save g_Save;
extern char s_pack_chara_pack_man0_pak[1], s_pack_chara_pack_wma0_pak[1], s_pack_chara_pack_man1_pak[1], s_pack_chara_pack_wma1_pak[1], s_pack_chara_pack_man2_pak[1],
    s_pack_chara_pack_wma2_pak[1], s_pack_chara_pack_man3_pak[1], s_pack_chara_pack_wma3_pak[1];
void NpcPack_Release(void)
{
    Save *s = &g_Save;
    char *p = 0;
    switch (s->phase) {
    case 0:
        if (!s->choice)
            p = s_pack_chara_pack_man0_pak;
        else if (s->choice == 1)
            p = s_pack_chara_pack_wma0_pak;
        break;
    case 1:
        if (!s->choice)
            p = s_pack_chara_pack_man1_pak;
        else if (s->choice == 1)
            p = s_pack_chara_pack_wma1_pak;
        break;
    case 2:
        if (!s->choice)
            p = s_pack_chara_pack_man2_pak;
        else if (s->choice == 1)
            p = s_pack_chara_pack_wma2_pak;
        break;
    case 3:
        if (!s->choice)
            p = s_pack_chara_pack_man3_pak;
        else if (s->choice == 1)
            p = s_pack_chara_pack_wma3_pak;
        break;
    }
    if (p) {
        Pak_ReleaseByName(p);
        Pak_Release(p);
    }
}
