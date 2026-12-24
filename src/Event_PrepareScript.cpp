#include "game/script.h"
#include "game/event.h"
extern "C" Script *Field_GetScript(void);

extern "C" void Event_PrepareScript(Event *o)
{
    Script *s = Field_GetScript();
    o->script.base = s->base;
    o->script.exitCode = s->exitCode;
    o->script.owner = s->owner;
    Script_PrepareSub(&o->script, o->scriptOffset);
}
