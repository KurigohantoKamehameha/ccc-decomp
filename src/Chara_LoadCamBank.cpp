#include "game/battle_unit.h"

extern "C" {
extern char s_chr_s_cam_bnk[1];
char *Chara_GetSlot(int);
int sprintf(char *, const char *, ...);
int CamBank_Load(char *);

void Chara_LoadCamBank(BattleUnit *unit)
{
    char path[256];
    sprintf(path, s_chr_s_cam_bnk, Chara_GetSlot(unit->kind));
    unit->camBank = CamBank_Load(path);
}
}
