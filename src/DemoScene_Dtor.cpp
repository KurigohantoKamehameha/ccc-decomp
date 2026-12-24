#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char DemoScene_vtable[1];

extern "C" void DemoScene_Dtor(struct DemoScene *t, int f)
{
    if (t) {
        t->vtable = DemoScene_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
