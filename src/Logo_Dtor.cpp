#include "game/funcs.h"
#include "game/protos.h"
#include "game/logo.h"
extern "C" char Logo_vtable[1];

extern "C" void Logo_Dtor(struct Logo *logo, int f)
{
    if (logo) {
        logo->vtable = Logo_vtable;
        Surface_Dtor(logo->surface, 2);
        Task_Dtor(logo, 0);
        if (f & 1)
            Mem_Free(logo);
    }
}
