#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char TitleScene_vtable[1];

extern "C" void TitleScene_Dtor(struct TitleScene *t, int f)
{
    if (t) {
        t->vtable = TitleScene_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
