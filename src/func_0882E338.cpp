#include "game/vec.h"
#include "game/actor.h"
extern "C" Vec3W *Actor_BackupPos(Actor *);
extern "C" void Vfpu_Vec3Add(Vec3W *, Vec3W *, Vec3W *);
extern "C" void func_0882E914(Actor *, Vec3W *);
extern "C" void func_0882E338(Actor *s)
{
    Vec3W pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Actor *actor = Actor_FindByKind(s->f3BC);
    if (actor) {
        Vec3W *base = Actor_BackupPos(actor);
        Vec3W copy, sum;
        pos.x = base->x;
        pos.y = base->y;
        pos.z = base->z;
        Vfpu_Vec3Add(&sum, &pos, &s->f3C0);
        copy.x = sum.x;
        copy.y = sum.y;
        copy.z = sum.z;
        pos = copy;
        func_0882E914(s, &pos);
        s->f330 = pos;
    }
}
