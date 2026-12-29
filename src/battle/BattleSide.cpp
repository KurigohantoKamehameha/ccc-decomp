#include "game/battle_movement.h"
#include "game/battle_side_funcs.h"
#include "game/mem_funcs.h"

void BattleSide_Dtor(BattleSide *side, int flag)
{
    if (side && (flag & 1))
        Mem_Free(side);
}

BattleSide *BattleSide_Ctor(BattleSide *a)
{
    a->pickedCmd = 0;
    a->cmdCount = 0;
    a->mpUsed = 0;
    a->pattern.cond.a = a->pattern.cond.b = a->pattern.cond.c = a->pattern.cond.d = a->pattern.cond.e =
        a->pattern.cond.f = a->pattern.cond.g = a->pattern.cond.h = 0;
    a->pattern.supportCmd = 0;
    a->pattern.supportAction = a->pattern.supportRate = 0;
    a->pattern.priority = 0;
    int i = 0;
    a->pattern.weight = 0;
    for (; i < 6; i++) {
        a->pattern.commands[i] = 0;
        a->pattern.rates[i] = 0;
    }
    a->houguCount = 0;
    a->action = -1;
    a->acting = 0;
    a->chainCount = 0;
    a->chainPos = 0;
    a->extraAttackCount = 0;
    a->startHp = 0;
    a->supportAction = 0;
    a->support.kind = -1;
    a->support.category = a->support.item = a->support.skill = -1;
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
