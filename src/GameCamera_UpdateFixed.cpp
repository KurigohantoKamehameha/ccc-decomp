#include "game/vec.h"

struct State {
    char pad[0x330];
    Vec3W current;
    char gap[0x7C];
    int kind;
    Vec3W offset;
};
extern "C" State *Actor_FindByKind(int);
extern "C" Vec3W *Actor_BackupPos(State *);
extern "C" void Vfpu_Vec3Add(Vec3W *, Vec3W *, Vec3W *);
extern "C" void GameCamera_ClampYaw(State *, Vec3W *);
extern "C" void GameCamera_UpdateFixed(State *s)
{
    Vec3W pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    State *actor = Actor_FindByKind(s->kind);
    if (actor) {
        Vec3W *base = Actor_BackupPos(actor);
        Vec3W copy, sum;
        pos.x = base->x;
        pos.y = base->y;
        pos.z = base->z;
        Vfpu_Vec3Add(&sum, &pos, &s->offset);
        copy.x = sum.x;
        copy.y = sum.y;
        copy.z = sum.z;
        pos = copy;
        GameCamera_ClampYaw(s, &pos);
        s->current = pos;
    }
}
