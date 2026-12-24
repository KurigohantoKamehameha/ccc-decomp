#include "game/save.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_hud.h"
extern "C" {
struct Arg { int v[7]; };


extern int g_Pad, g_ResultSe, g_ResultPhase;
extern unsigned char g_ResultHasMoney;
extern void *g_Sound;
void BattleHud_OpenCmdPanel(BattleHud *, int, bool, int, int);
void Pad_Clear(int *);
int Chara_GetMaxMp(int);
int Chara_GetMaxHp(int);
void Sound_ReleaseSe(void *, int, int);
void FadeRect_FadeIn(void *);
void BattleHud_StartResult(BattleHud *s, Arg arg)
{
    BattleHud_OpenCmdPanel(s, -1, 1, 0, 1);
    s->helpVisible = 0;
    s->cmdPanelVisible = 0;
    s->resultVisible = 1;
    s->resultSkipped = 0;
    *(Arg *)&s->resultLevel = arg;
    s->resultState = 0;
    s->resultPage = 0;
    *((char *)s + 0x7CC) = 0;
    *(float *)((char *)s + 0x7D4) = 0;
    for (int i = 0; i < 2; i++) {
        s->recoveryMarkers[i].on = 0;
        s->damageMarkers[i].on = 0;
    }
    g_Save.totalExp += s->resultExp;
    Pad_Clear(&g_Pad);
    s->resultFrame = 0;
    g_ResultHasMoney = s->resultMoney > 0;
    s->prevLevel = s->resultLevel;
    Battle *b = Battle_Get();
    if (!b) {
        BattleUnit **units = b->units;
        s->prevMasterMaxMp = Chara_GetMaxMp(((int)units[2]->actor));
        s->prevMaxHp = Chara_GetMaxHp(((int)units[0]->actor));
        s->prevMaxMp = Chara_GetMaxMp(((int)units[0]->actor));
    }
    s->f888 = g_Save.paramPoints;
    int w = -1;
    if (s->dropCategory != -1 && s->dropItem != -1)
        w = 0;
    g_ResultPhase = w;
    if (g_ResultSe != -1) {
        Sound_ReleaseSe(g_Sound, g_ResultSe, 5);
        g_ResultSe = -1;
    }
    FadeRect_FadeIn((char *)s + 0x580);
}
}
