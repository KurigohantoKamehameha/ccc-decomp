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
    s->f814 = 0;
    s->f744 = 0;
    s->f745 = 1;
    s->f868 = 0;
    *(Arg *)&s->f840 = arg;
    s->f85C = 0;
    s->f864 = 0;
    *((char *)s + 0x7CC) = 0;
    *(float *)((char *)s + 0x7D4) = 0;
    for (int i = 0; i < 2; i++) {
        s->f78C[i].on = 0;
        s->f74C[i].on = 0;
    }
    g_Save.fCDC += s->f844;
    Pad_Clear(&g_Pad);
    s->f860 = 0;
    g_ResultHasMoney = s->f848 > 0;
    s->f878 = s->f840;
    Battle *b = Battle_Get();
    if (!b) {
        BattleUnit **units = b->units;
        s->f87C = Chara_GetMaxMp(((int)units[2]->actor));
        s->f880 = Chara_GetMaxHp(((int)units[0]->actor));
        s->f884 = Chara_GetMaxMp(((int)units[0]->actor));
    }
    s->f888 = g_Save.fCCC;
    int w = -1;
    if (s->f84C != -1 && s->f850 != -1)
        w = 0;
    g_ResultPhase = w;
    if (g_ResultSe != -1) {
        Sound_ReleaseSe(g_Sound, g_ResultSe, 5);
        g_ResultSe = -1;
    }
    FadeRect_FadeIn((char *)s + 0x580);
}
}
