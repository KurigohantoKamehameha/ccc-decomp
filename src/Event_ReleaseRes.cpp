#include "game/event.h"

extern "C" int FieldEffect_DeleteEventEffects();
extern "C" int EventRes_ReleaseAll(int, int);
extern "C" int EventRes_ReleasePaks(int);

extern "C" void Event_ReleaseRes(Event *p0)
{
    FieldEffect_DeleteEventEffects();
    EventRes_ReleaseAll(((int)p0->res), 0x1);
    EventRes_ReleasePaks(((int)p0->res));
}
