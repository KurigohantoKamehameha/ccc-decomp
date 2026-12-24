#include "game/vec.h"
#include "game/actor.h"
#include "game/battle_unit.h"
extern "C" void BattleUnit_UpdateMove(BattleUnit *), BattleUnit_UpdateTurn(BattleUnit *), Actor_SetPosVec(Actor *, Vec3W *),
    Actor_SetRotationVec(Actor *, Vec3W *), func_08810A0C(void *);
extern "C" void BattleUnit_UpdateTransform(BattleUnit *s)
{
    Vec3W *a = ((Vec3W *)&s->position), *b = ((Vec3W *)&s->rotation);
    if (!s->ready) {
        (*(Vec3W *)&s->actor->prevPosition) = *a;
        (*(Vec3W *)&s->actor->prevRot) = *b;
    }
    BattleUnit_UpdateMove(s);
    BattleUnit_UpdateTurn(s);
    Actor_SetPosVec(s->actor, a);
    Actor_SetRotationVec(s->actor, b);
    if (s->ready) {
        s->ready = 0;
        if (s->actor)
            func_08810A0C(((char *)&s->actor->motion));
    }
}
