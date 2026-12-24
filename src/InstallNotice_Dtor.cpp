#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" char InstallNotice_vtable[];

extern "C" void InstallNotice_Dtor(InstallNotice *o, int flag)
{
    if (o) {
        o->vtable = InstallNotice_vtable;
        o->done = 1;
        Surface_Dtor(((char *)&o->surface), 2);
        Task_Dtor(o, 0);
        if (flag & 1)
            Mem_Free(o);
    }
}
