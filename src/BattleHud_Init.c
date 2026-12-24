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
    Layout_Init(&hud->supportLayout);
    __vec_new(hud->damageLayouts, 2, 0x60, Layout_Init);
    Layout_Init(&hud->resultLayout);
    Layout_Init(&hud->evenLayout);
    __vec_new(hud->recoveryLayouts, 2, 0x60, Layout_Init);
    Layout_Init(&hud->turnLimitLayout);
    Layout_Init(&hud->vsLayout);
    Layout_Init(&hud->l3C0);
    Layout_Init(&hud->l420);
    Layout_Init(&hud->helpLayout);
    __vec_new(hud->damageSurfaces, 2, 0x50, Surface_Ctor);
    FadeRect_Ctor(hud->resultFade, 0xc0000000, 5, 0, 0);
    FadeRect_Ctor(hud->messageFade, 0xc0000000, 2, 0, 0);
    PopupDialog_Ctor(hud->dialog);
    FileBuf_Ctor(hud->text);
    HudHelp_Ctor(&hud->helpFrame);
    HudText_Ctor(&hud->message);
    hud->f858 = 0;
    hud->f854 = 0;
    hud->resultMoney = 0;
    hud->resultExp = 0;
    hud->resultLevel = 0;
    hud->dropItem = -1;
    hud->dropCategory = -1;
    Layout_Ctor(&hud->indicator);
    ScrollBar_Ctor(hud->scrollBar);
    __vec_new(hud->scrollStates, 3, 0x40, ScrollBarState_Init);
    BattleHud_LoadFiles(hud);
    return hud;
}
