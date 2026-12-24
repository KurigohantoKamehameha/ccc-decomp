#include "game/event.h"
#include "game/actor_funcs.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
extern "C" {
void Event_LoadPak(Event *e, int *arg)
{
    if (e->replaceNextPak != 0) {
        EventRes_ReplacePak(e->res, (const char *)arg);
        e->replaceNextPak = 0;
    } else {
        ActorMgr_DeleteStepEffects();
        EventRes_ReleaseById(e->res, 0, 0);
        EventRes_ReleasePakById(e->res, 0);
        EventRes_RequestPak(e->res, (const char *)arg, 0, 0, 0);
    }
    e->state = 1;
}
}
