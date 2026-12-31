#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/event_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct W {
    char d[0x16C];
    ORIGINAL_CTOR(W, (int a, int b, int c, int d), (void *, int, int, int, int), (self, a, b, c, d), EventModel_Ctor);
};

struct S {
    REF(W) w;
    int v;
    int x;
};

struct EventRes {
    char p[0x2658];
    S s[10];
    char q[0x2CE4 - 0x2658 - 120];
    int n;
};

extern "C" void EventRes_AddModel(EventRes *eventRes, Addr a, int b)
{
    if (eventRes->n < 10) {
        int i, idx = 0;
        for (i = 0; i < 10; i++) {
            if (!eventRes->s[eventRes->n].w)
                break;
            idx++;
        }
        W *w = new W(0x10C, 0x44, 0x1C, 1);
        eventRes->s[idx].w = w;
        EventModel_SetPath((EventModel *)w, (const char *)a);
        eventRes->s[idx].v = b;
        eventRes->n++;
    }
}
