#include "game/funcs.h"
typedef struct {
    char pad[8];
    int choice, phase;
} Save;
extern Save g_Save;
extern char s_pack_chara_pack_man0[1], s_pack_chara_pack_wma0[1], s_pack_chara_pack_man1[1], s_pack_chara_pack_wma1[1];
extern char s_pack_chara_pack_man2[1], s_pack_chara_pack_wma2[1], s_pack_chara_pack_man3[1], s_pack_chara_pack_wma3[1];
extern void NpcPack_Release(void), Player_ReleaseModel(void);
int NpcPack_Request(int phase)
{
    Save *save = &g_Save;
    if (save->phase == phase)
        return 0;
    Player_ReleaseModel();
    NpcPack_Release();
    char *path = 0;
    switch (phase) {
    case 0:
        if (!save->choice)
            path = s_pack_chara_pack_man0;
        else if (save->choice == 1)
            path = s_pack_chara_pack_wma0;
        break;
    case 1:
        if (!save->choice)
            path = s_pack_chara_pack_man1;
        else if (save->choice == 1)
            path = s_pack_chara_pack_wma1;
        break;
    case 2:
        if (!save->choice)
            path = s_pack_chara_pack_man2;
        else if (save->choice == 1)
            path = s_pack_chara_pack_wma2;
        break;
    case 3:
        if (!save->choice)
            path = s_pack_chara_pack_man3;
        else if (save->choice == 1)
            path = s_pack_chara_pack_wma3;
        break;
    }
    if (path) {
        Pak_Request(path, 0, -1, 0, 0);
        return 1;
    }
    return 0;
}
