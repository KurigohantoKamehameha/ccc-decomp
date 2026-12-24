#include "game/vec.h"
#include "game/actor.h"
#include "game/battle_unit.h"
extern "C" void BattleUnit_UpdateMove(BattleUnit *), BattleUnit_UpdateTurn(BattleUnit *), Actor_SetPosVec(Actor *, Vec3W *),
    Actor_SetRotationVec(Actor *, Vec3W *), func_08810A0C(void *);
extern "C" void BattleUnit_UpdateTransform(BattleUnit *unit)
{
    Vec3W *a = ((Vec3W *)&unit->position), *b = ((Vec3W *)&unit->rotation);
    if (!unit->ready) {
        (*(Vec3W *)&unit->actor->prevPosition) = *a;
        (*(Vec3W *)&unit->actor->prevRot) = *b;
    }
    BattleUnit_UpdateMove(unit);
    BattleUnit_UpdateTurn(unit);
    Actor_SetPosVec(unit->actor, a);
    Actor_SetRotationVec(unit->actor, b);
    if (unit->ready) {
        unit->ready = 0;
        if (unit->actor)
            func_08810A0C(((char *)&unit->actor->motion));
    }
}
