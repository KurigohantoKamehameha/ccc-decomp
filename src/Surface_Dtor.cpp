#include "game/panel_surface.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
extern "C" char Surface_vtable[1];

void Surface_Dtor(Surface *surface, int f)
{
    if (surface) {
        surface->vtable = Surface_vtable;
        if (f & 1)
            Mem_Free(surface);
    }
}
