#include "game/funcs.h"
#include "game/select.h"
#include "game/layout.h"
extern "C" char Select_vtable[1];
extern "C" void Layout_Dtor(void *, int);

extern "C" void Select_Dtor(struct Select *t, int f)
{
    if (t) {
        t->vtable = Select_vtable;
        Layout_Dtor(t->indicator, 2);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
