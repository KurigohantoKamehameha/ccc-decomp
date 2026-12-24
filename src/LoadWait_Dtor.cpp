#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char LoadWait_vtable[1];

extern "C" void LoadWait_Dtor(struct LoadWait *t, int f)
{
    if (t) {
        t->vtable = LoadWait_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
