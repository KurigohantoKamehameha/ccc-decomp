#include "game/vec.h"

struct Actor {
    char pad[0x630], data[0x410];
    Vec3W a, b;
};
struct State {
    Actor *actor;
    char pad[0x2C];
    Vec3W a, b;
    char gap[0x11F9];
    unsigned char flag;
};
extern "C" void func_08844358(State *), func_088443F0(State *), Actor_SetPosVec(Actor *, Vec3W *),
    Actor_SetRotationVec(Actor *, Vec3W *), func_08810A0C(void *);
extern "C" void func_088441B0(State *s)
{
    Vec3W *a = &s->a, *b = &s->b;
    if (!s->flag) {
        s->actor->a = *a;
        s->actor->b = *b;
    }
    func_08844358(s);
    func_088443F0(s);
    Actor_SetPosVec(s->actor, a);
    Actor_SetRotationVec(s->actor, b);
    if (s->flag) {
        s->flag = 0;
        if (s->actor)
            func_08810A0C(s->actor->data);
    }
}
