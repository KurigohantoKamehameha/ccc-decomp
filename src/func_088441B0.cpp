struct Vec {
    float x, y, z;
    int w;
};
struct Actor {
    char pad[0x630], data[0x410];
    Vec a, b;
};
struct State {
    Actor *actor;
    char pad[0x2C];
    Vec a, b;
    char gap[0x11F9];
    unsigned char flag;
};
extern "C" void func_08844358(State *), func_088443F0(State *), Actor_SetPosVec(Actor *, Vec *),
    Actor_SetRotationVec(Actor *, Vec *), func_08810A0C(void *);
extern "C" void func_088441B0(State *s)
{
    Vec *a = &s->a, *b = &s->b;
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
