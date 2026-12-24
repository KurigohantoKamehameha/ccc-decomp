#include "game/funcs.h"
#include "game/panel_surface.h"
extern "C" char Surface_vtable[1];

extern "C" void Surface_Dtor(Surface *surface, int f)
{
    if (surface) {
        surface->vtable = Surface_vtable;
        if (f & 1)
            Mem_Free(surface);
    }
}
