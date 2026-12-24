#include "game/battle_unit.h"

extern "C" {
extern int BattleUnit_CheckCond(BattleUnit *, int);
extern void BattleUnit_CreateEffectAt(BattleUnit *, int, int, void *, float, float, float);
extern int Effect_NeedsUnitMatrix(int, int);
extern void Model_GetWorldMatrixById(void *, void *, void *);

int BattleUnit_StartEffectAt(BattleUnit *unit, int id, int b, int c, float x, float y, float z)
{
    int result = BattleUnit_CheckCond(unit, c);
    if (result) {
        BattleUnit_CreateEffectAt(unit, id, b, 0, x, y, z);
        if (Effect_NeedsUnitMatrix(id, unit->kind))
            Model_GetWorldMatrixById(((char *)unit->actor) + 0x3F0, 0, unit->effectMatrix);
    }
    return result;
}
}
