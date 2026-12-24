#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/field_effect_funcs.h"

void Event_ReleaseRes(Event *p0)
{
    FieldEffect_DeleteEventEffects();
    EventRes_ReleaseAll(p0->res, 0x1);
    EventRes_ReleasePaks(p0->res);
}
