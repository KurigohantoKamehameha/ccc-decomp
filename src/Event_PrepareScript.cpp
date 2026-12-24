#include "game/script.h"
#include "game/event.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/script_funcs.h"

void Event_PrepareScript(Event *o)
{
    Script *s = (Script *)Field_GetScript();
    o->script.base = s->base;
    o->script.exitCode = s->exitCode;
    o->script.owner = s->owner;
    Script_PrepareSub(&o->script, o->scriptOffset);
}
