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
void Battle_Init(Battle *battle, Arg *arg)
{
    Field_SetEnabled(0, 1);
    List_PushBack(g_TaskList, battle);
    Task_SetPriority(battle, 2);
    GameCamera_SetFov(g_Camera, 0.785398185f);
    GameCamera_SetRoll(g_Camera, 0.0f);
    GameCamera_HaltShake(g_Camera);
    Battle_OpenEffects(battle);
    g_Battle = battle;
    for (int i = 0; i < 4; i++) {
        battle->units[i] = 0;
        battle->undying[i] = 0;
    }
    battle->battleId = -1;
    battle->flags = 0;
    for (int i = 0; i < 4; i++) {
        battle->slotIds[i] = -1;
        battle->paramIds[i] = -1;
        battle->unitParams[i] = 0;
        battle->f88[i] = -1;
        battle->modelVariants[i] = 1;
        battle->costumes[i] = -1;
        battle->paramOffsets[i] = 0;
    }
    battle->battleArea = 0x82;
    battle->turnLimit = 0;
    *(Arg *)&battle->battleId = *arg;
    battle->outcome = 0;
    battle->actionCount = 0;
    battle->perfectFlags = 0;
    Battle_ResetCmds(battle);
    Battle_SetChain(battle, 0);
    for (int i = 0; i < 2; i++) {
        battle->revived[i] = 0;
        battle->reviveHpPercent[i] = 0;
        for (int j = 0; j < 6; j++) {
            battle->side[i].lastCmds[j] = 0;
            battle->side[i].prevSkillUsed[j] = 0;
        }
    }
    battle->perfectFlags |= 1;
}
}
