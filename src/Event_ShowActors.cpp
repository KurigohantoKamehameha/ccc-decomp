#include "game/actor_funcs.h"
#include "game/event_funcs.h"

struct H {
    int v;

    H() : v(-1) {}
};

struct O {
    char p[0x88];
    H ids[20];
    int n;
};

void Event_ShowActors(int *o)
{
    int i;
    for (i = 0; i < ((O *)o)->n; i++) {
        if (((O *)o)->ids[i].v >= 0) {
            Actor *a = Actor_FindByKind(((O *)o)->ids[i].v);
            a->stateFlags = a->stateFlags & ~0x4000;
        }
        ((O *)o)->ids[i] = H();
    }
    ((O *)o)->n = 0;
}
