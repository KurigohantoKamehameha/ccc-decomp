#include "game/battle.h"

extern "C" {
struct Arg { int w[35]; };
struct Cfg { int f50, f54, f58[4], f68[4], f78[4], f88[4], f98[4], fA8[4], fB8, fBC, fC0, fC4, fC8, fCC[4]; };
extern void *g_TaskList;
extern void *g_Camera;
void Field_SetEnabled(int, int);
void List_PushBack(void *, Battle *);
void Task_SetPriority(Battle *, int);
void GameCamera_SetFov(void *, float);
void GameCamera_SetRoll(void *, float);
void GameCamera_HaltShake(void *);
void Battle_OpenEffects(Battle *);
void Battle_ResetCmds(Battle *);
void Battle_SetChain(Battle *, int);
void Battle_Init(Battle *b, Arg *arg)
{
    Field_SetEnabled(0, 1);
    List_PushBack(g_TaskList, b);
    Task_SetPriority(b, 2);
    GameCamera_SetFov(g_Camera, 0.785398185f);
    GameCamera_SetRoll(g_Camera, 0.0f);
    GameCamera_HaltShake(g_Camera);
    Battle_OpenEffects(b);
    g_Battle = b;
    for (int i = 0; i < 4; i++) {
        b->units[i] = 0;
        b->f3FC[i] = 0;
    }
    b->battleId = -1;
    b->flags = 0;
    for (int i = 0; i < 4; i++) {
        b->slotIds[i] = -1;
        b->f68[i] = -1;
        b->fCC[i] = 0;
        b->f88[i] = -1;
        b->f98[i] = 1;
        b->fA8[i] = -1;
        b->f78[i] = 0;
    }
    b->fB8 = 0x82;
    b->turnLimit = 0;
    *(Arg *)&b->battleId = *arg;
    b->fC0 = 0;
    b->fC4 = 0;
    b->fC8 = 0;
    Battle_ResetCmds(b);
    Battle_SetChain(b, 0);
    for (int i = 0; i < 2; i++) {
        b->revived[i] = 0;
        b->reviveHpPercent[i] = 0;
        for (int j = 0; j < 6; j++) {
            b->side[i].f18[j] = 0;
            b->side[i].prevSkillUsed[j] = 0;
        }
    }
    b->fC8 |= 1;
}
}
