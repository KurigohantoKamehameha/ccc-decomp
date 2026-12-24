#include "game/battle_unit.h"
#include "game/cam_bank_funcs.h"
#include "game/chara_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char s_chr_s_cam_bnk[1];
char *Chara_GetSlot(int);

void Chara_LoadCamBank(BattleUnit *unit)
{
    char path[256];
    sprintf(path, s_chr_s_cam_bnk, Chara_GetSlot(unit->kind));
    unit->camBank = (int)CamBank_Load((int)path);
}
}
