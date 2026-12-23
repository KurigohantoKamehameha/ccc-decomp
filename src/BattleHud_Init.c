#include "game/battle_hud.h"

int FileBuf_Ctor();
int HudHelp_Ctor();
int HudText_Ctor();
int BattleHud_LoadFiles();
int PopupDialog_Ctor();
int Layout_Ctor();
int ScrollBarState_Init();
int ScrollBar_Ctor();
int Layout_Init();
int Surface_Ctor();
int FadeRect_Ctor();
int __vec_new();

struct BattleHud *BattleHud_Init(struct BattleHud *hud)

{
  Layout_Init();
  Layout_Init(&hud->l60);
  __vec_new(hud->lC0,2,0x60,Layout_Init);
  Layout_Init(&hud->l180);
  Layout_Init(&hud->l1E0);
  __vec_new(hud->l240,2,0x60,Layout_Init);
  Layout_Init(&hud->l300);
  Layout_Init(&hud->l360);
  Layout_Init(&hud->l3C0);
  Layout_Init(&hud->l420);
  Layout_Init(&hud->l480);
  __vec_new(hud->f4E0,2,0x50,Surface_Ctor);
  FadeRect_Ctor(hud->f580,0xc0000000,5,0,0);
  FadeRect_Ctor(hud->f5B0,0xc0000000,2,0,0);
  PopupDialog_Ctor(hud->f5E0);
  FileBuf_Ctor(hud->f710);
  HudHelp_Ctor(&hud->f720);
  HudText_Ctor(&hud->f730);
  hud->f858 = 0;
  hud->f854 = 0;
  hud->f848 = 0;
  hud->f844 = 0;
  hud->f840 = 0;
  hud->f850 = -1;
  hud->f84C = -1;
  Layout_Ctor(&hud->l920);
  ScrollBar_Ctor(hud->f980);
  __vec_new(hud->fA10,3,0x40,ScrollBarState_Init);
  BattleHud_LoadFiles(hud);
  return hud;
}
