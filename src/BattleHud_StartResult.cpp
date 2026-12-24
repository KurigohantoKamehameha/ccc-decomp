#include "game/save.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_hud.h"
extern "C" {
struct Arg {
    int v[7];
};

extern int g_Pad, g_ResultSe, g_ResultPhase;
extern unsigned char g_ResultHasMoney;
extern void *g_Sound;
void BattleHud_OpenCmdPanel(BattleHud *, int, bool, int, int);
void Pad_Clear(int *);
int Chara_GetMaxMp(int);
int Chara_GetMaxHp(int);
void Sound_ReleaseSe(void *, int, int);
void FadeRect_FadeIn(void *);

void BattleHud_StartResult(BattleHud *hud, Arg arg)
{
    BattleHud_OpenCmdPanel(hud, -1, 1, 0, 1);
    hud->helpVisible = 0;
    hud->cmdPanelVisible = 0;
    hud->resultVisible = 1;
    hud->resultSkipped = 0;
    *(Arg *)&hud->resultLevel = arg;
    hud->resultState = 0;
    hud->resultPage = 0;
    *((char *)hud + 0x7CC) = 0;
    *(float *)((char *)hud + 0x7D4) = 0;
    for (int i = 0; i < 2; i++) {
        hud->recoveryMarkers[i].on = 0;
        hud->damageMarkers[i].on = 0;
    }
    g_Save.totalExp += hud->resultExp;
    Pad_Clear(&g_Pad);
    hud->resultFrame = 0;
    g_ResultHasMoney = hud->resultMoney > 0;
    hud->prevLevel = hud->resultLevel;
    Battle *b = Battle_Get();
    if (!b) {
        BattleUnit **units = b->units;
        hud->prevMasterMaxMp = Chara_GetMaxMp(((int)units[2]->actor));
        hud->prevMaxHp = Chara_GetMaxHp(((int)units[0]->actor));
        hud->prevMaxMp = Chara_GetMaxMp(((int)units[0]->actor));
    }
    hud->oldParamPoints = g_Save.paramPoints;
    int w = -1;
    if (hud->dropCategory != -1 && hud->dropItem != -1)
        w = 0;
    g_ResultPhase = w;
    if (g_ResultSe != -1) {
        Sound_ReleaseSe(g_Sound, g_ResultSe, 5);
        g_ResultSe = -1;
    }
    FadeRect_FadeIn((char *)hud + 0x580);
}
}
