#include "game/actor.h"
#include "game/rng.h"

extern "C" int rand(void);

namespace {


}


extern "C" int FieldStatus_GetFlags(void);
extern "C" int Actor_RollPartnerGuard(Actor *actor)
{
    if (actor->kind) {
        return 0;
    }
    unsigned int flags = actor->flags;
    if (!(flags & 0x14000)) {
        return 0;
    }
    if ((flags & 0x4000) && !actor->partner) {
        return 0;
    }
    if (FieldStatus_GetFlags() & 0x20) {
        return 1;
    }
    Rng random;
    if (random.Next() % 30 < 10) {
        return 1;
    }
    return 0;
}
