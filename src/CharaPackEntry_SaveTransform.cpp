#include "game/vec.h"

struct State {int f0;void *actor;char gap[0x48];Vec3W position,angles;};
extern "C" Vec3W *Actor_BackupPos(void *),*func_08809BA8(void *);
extern "C" void CharaPackEntry_SaveTransform(State *s)
{
    if(s->actor) {
        Vec3W copy;
        Vec3W *v=Actor_BackupPos(s->actor);
        if(v)copy=*v;
        s->position=copy;
        v=func_08809BA8(s->actor);
        if(v)copy=*v;
        s->angles=copy;
    }
}
