#include "game/battle_movement.h"
#include "game/battle_side_funcs.h"
#include "game/mem_funcs.h"

void BattleSide_Dtor(BattleSide *side, int flag)
{
    if (side && (flag & 1))
        Mem_Free(side);
}

BattleSide *BattleSide_Ctor(BattleSide *battleSide)
{
    battleSide->pickedCmd = 0;
    battleSide->cmdCount = 0;
    battleSide->mpUsed = 0;
    battleSide->pattern.cond.a = battleSide->pattern.cond.b = battleSide->pattern.cond.c = battleSide->pattern.cond.d =
        battleSide->pattern.cond.e = battleSide->pattern.cond.f = battleSide->pattern.cond.g =
            battleSide->pattern.cond.h = 0;
    battleSide->pattern.supportCmd = 0;
    battleSide->pattern.supportAction = battleSide->pattern.supportRate = 0;
    battleSide->pattern.priority = 0;
    int i = 0;
    battleSide->pattern.weight = 0;
    for (; i < 6; i++) {
        battleSide->pattern.commands[i] = 0;
        battleSide->pattern.rates[i] = 0;
    }
    battleSide->houguCount = 0;
    battleSide->action = -1;
    battleSide->acting = 0;
    battleSide->chainCount = 0;
    battleSide->chainPos = 0;
    battleSide->extraAttackCount = 0;
    battleSide->startHp = 0;
    battleSide->supportAction = 0;
    battleSide->support.kind = -1;
    battleSide->support.category = battleSide->support.item = battleSide->support.skill = -1;
    for (i = 0; i <= 5; i++) {
        battleSide->cmd[i] = 0;
        battleSide->lastCmds[i] = 0;
        battleSide->used[i] = 0;
        battleSide->hiddenRolls[i] = 0;
        battleSide->paralyzed[i] = 0;
        battleSide->freeCmds[i] = 0;
        battleSide->skillUsed[i] = 0;
        battleSide->prevSkillUsed[i] = 0;
        battleSide->results[i] = 0;
    }
    return battleSide;
}
