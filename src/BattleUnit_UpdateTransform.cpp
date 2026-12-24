#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/look_at_funcs.h"

void BattleUnit_UpdateTransform(BattleUnit *unit)
{
    Vec3W *a = ((Vec3W *)&unit->position), *b = ((Vec3W *)&unit->rotation);
    if (!unit->ready) {
        (*(Vec3W *)&unit->actor->prevPosition) = *a;
        (*(Vec3W *)&unit->actor->prevRot) = *b;
    }
    BattleUnit_UpdateMove(unit);
    BattleUnit_UpdateTurn((BattleUnitView *)unit);
    Actor_SetPosVec(unit->actor, a);
    Actor_SetRotationVec(unit->actor, b);
    if (unit->ready) {
        unit->ready = 0;
        if (unit->actor)
            LookAt_SetPendingFlag1(&unit->actor->motion);
    }
}
