#include "game/battle_side_funcs.h"
#include "game/mem_funcs.h"

void BattleSide_Dtor(Side *side, int flag)
{
    if (side && (flag & 1))
        Mem_Free(side);
}

typedef struct Side {
    int cmd[6], lastCmds[6];
    unsigned char used[6], hiddenRolls[6], paralyzed[6], freeCmds[6];
    int pickedCmd, cmdCount, mpUsed, supportCmd, supportCmdAction, supportRate, commands[6], rates[6], condA, condB,
        condC, condD, condE, condF, condG, condH, weight, priority, houguCount, action;
    unsigned char acting, skillUsed[6], prevSkillUsed[9];
    int chainCount, chainPos, extraAttackCount, results[6], startHp, supportAction, supportKind, supportCategory,
        supportItem, supportSkill;
} Side;

Side *BattleSide_Ctor(Side *a)
{
    a->pickedCmd = 0;
    a->cmdCount = 0;
    a->mpUsed = 0;
    a->condA = a->condB = a->condC = a->condD = a->condE = a->condF = a->condG = a->condH = 0;
    a->supportCmd = 0;
    a->supportCmdAction = a->supportRate = 0;
    a->priority = 0;
    int i = 0;
    a->weight = 0;
    for (; i < 6; i++) {
        a->commands[i] = 0;
        a->rates[i] = 0;
    }
    a->houguCount = 0;
    a->action = -1;
    a->acting = 0;
    a->chainCount = 0;
    a->chainPos = 0;
    a->extraAttackCount = 0;
    a->startHp = 0;
    a->supportAction = 0;
    a->supportKind = -1;
    a->supportCategory = a->supportItem = a->supportSkill = -1;
    for (i = 0; i <= 5; i++) {
        a->cmd[i] = 0;
        a->lastCmds[i] = 0;
        a->used[i] = 0;
        a->hiddenRolls[i] = 0;
        a->paralyzed[i] = 0;
        a->freeCmds[i] = 0;
        a->skillUsed[i] = 0;
        a->prevSkillUsed[i] = 0;
        a->results[i] = 0;
    }
    return a;
}
