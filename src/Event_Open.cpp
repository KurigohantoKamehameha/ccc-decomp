#include "game/funcs.h"
#include "game/actor_funcs.h"
extern "C" char D_11F4004[];
extern "C" char D_11F4005[];
struct T;
extern "C" struct T *g_Event;
extern "C" void Event_Ctor(struct T *, int);
extern "C" void FieldEffect_DeleteById(void *);
extern "C" void FieldEffect_DeleteById(void *);

extern "C" void Event_Open(int a, int arg1, int arg2, int arg3)
{
    ActorMgr_DeleteStepEffects();
    FieldEffect_DeleteById(D_11F4004);
    FieldEffect_DeleteById(D_11F4005);
    if (!g_Event) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x1D0);
        if (p) {
            Event_Ctor(p, a);
            r = p;
        }
        g_Event = r;
    }
}
