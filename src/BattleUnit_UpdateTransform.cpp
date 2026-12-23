#include "game/vec.h"
#include "game/actor.h"
struct State {
    Actor *actor;
    char pad[0x2C];
    Vec3W position, rotation;
    char gap[0x11F9];
    unsigned char flag;
};
extern "C" void BattleUnit_UpdateMove(State *), BattleUnit_UpdateTurn(State *), Actor_SetPosVec(Actor *, Vec3W *),
    Actor_SetRotationVec(Actor *, Vec3W *), func_08810A0C(void *);
extern "C" void BattleUnit_UpdateTransform(State *s)
{
    Vec3W *a = &s->position, *b = &s->rotation;
    if (!s->flag) {
        (*(Vec3W *)&s->actor->prevPosition) = *a;
        (*(Vec3W *)&s->actor->prevRot) = *b;
    }
    BattleUnit_UpdateMove(s);
    BattleUnit_UpdateTurn(s);
    Actor_SetPosVec(s->actor, a);
    Actor_SetRotationVec(s->actor, b);
    if (s->flag) {
        s->flag = 0;
        if (s->actor)
            func_08810A0C(((char *)&s->actor->motion));
    }
}
