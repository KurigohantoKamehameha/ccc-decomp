#include "game/battle_unit.h"

extern "C" int BattleUnit_CheckCond(BattleUnit *, int);
extern "C" int BattleUnit_CreateEffect(BattleUnit *, int, int, int, int, int);
extern "C" int Effect_NeedsUnitMatrix(int, int);
extern "C" int Model_GetWorldMatrixById(void *, int, void *);

extern "C" int BattleUnit_StartEffect(BattleUnit *unit, int id, int slot, int target, int mode, int p5)
{
    if (slot < 0) {
        return 0;
    }
    int r0 = BattleUnit_CheckCond(unit, p5);
    if (r0 != 0) {
        BattleUnit_CreateEffect(unit, id, slot, target, mode, 0);
        int r2 = Effect_NeedsUnitMatrix(id, unit->kind);
        if (r2 == 0) {
            return r0;
        }
        Model_GetWorldMatrixById(((char *)unit->actor + 1008), 0, ((char *)&unit->effectMatrix));
        return r0;
    }
    return r0;
}
