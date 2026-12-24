#include "game/funcs.h"
#include "game/panel_surface.h"
extern "C" char Surface_vtable[1];

extern "C" void Surface_Dtor(struct Surface *t, int f)
{
    if (t) {
        t->vtable = Surface_vtable;
        if (f & 1)
            Mem_Free(t);
    }
}
