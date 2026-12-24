#include "game/actor_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/mem_funcs.h"
#include "game/event_globals.h"
struct T;

void Event_Open(int a)
{
    ActorMgr_DeleteStepEffects();
    FieldEffect_DeleteById(0x11F4004);
    FieldEffect_DeleteById(0x11F4005);
    if (!g_Event) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x1D0);
        if (p) {
            Event_Ctor(p, a);
            r = p;
        }
        g_Event = (Event *)r;
    }
}
