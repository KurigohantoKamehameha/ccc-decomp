struct Vec {
    float x, y, z;
    int w;
};
struct State {
    char pad[0x330];
    Vec current;
    char gap[0x7C];
    int kind;
    Vec offset;
};
extern "C" State *Actor_FindByKind(int);
extern "C" Vec *Actor_BackupPos(State *);
extern "C" void Vfpu_Vec3Add(Vec *, Vec *, Vec *);
extern "C" void func_0882E914(State *, Vec *);
extern "C" void func_0882E338(State *s)
{
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    State *actor = Actor_FindByKind(s->kind);
    if (actor) {
        Vec *base = Actor_BackupPos(actor);
        Vec copy, sum;
        pos.x = base->x;
        pos.y = base->y;
        pos.z = base->z;
        Vfpu_Vec3Add(&sum, &pos, &s->offset);
        copy.x = sum.x;
        copy.y = sum.y;
        copy.z = sum.z;
        pos = copy;
        func_0882E914(s, &pos);
        s->current = pos;
    }
}
