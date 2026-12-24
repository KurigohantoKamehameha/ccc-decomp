#include "game/funcs.h"
#include "game/choice.h"
#include "game/layout.h"
extern "C" char Choice_vtable[1];
extern "C" void Layout_Dtor(void *, int);

extern "C" void Choice_Dtor(struct Choice *t, int f)
{
    if (t) {
        t->vtable = Choice_vtable;
        Layout_Dtor(t->surface, 2);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
