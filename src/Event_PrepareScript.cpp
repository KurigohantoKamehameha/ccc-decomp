#include "game/script.h"

struct Obj { char pad0[4]; int f4; char pad8[0xD8]; Script script; };
extern "C" Script *func_0896852C(void);

extern "C" void Event_PrepareScript(Obj *o)
{
    Script *s = func_0896852C();
    o->script.base = s->base;
    o->script.exitCode = s->exitCode;
    o->script.owner = s->owner;
    Script_PrepareSub(&o->script, o->f4);
}
