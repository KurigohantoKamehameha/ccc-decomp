#include "game/script.h"

struct Obj { char pad0[4]; int f4; char pad8[0xD8]; Script script; };
extern "C" Script *Field_GetScript(void);

extern "C" void Event_PrepareScript(Obj *o)
{
    Script *s = Field_GetScript();
    o->script.base = s->base;
    o->script.exitCode = s->exitCode;
    o->script.owner = s->owner;
    Script_PrepareSub(&o->script, o->f4);
}
