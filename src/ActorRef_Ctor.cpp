#include "game/actor_ref_funcs.h"

struct R {
    void *effect;
};

void *ActorRef_Ctor(void *rArg)
{
    R *r = (R *)rArg;
    r->effect = 0;
    return r;
}
