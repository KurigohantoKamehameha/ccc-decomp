#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" char InstallNotice_vtable[];

extern "C" void InstallNotice_Dtor(InstallNotice *installNotice, int flag)
{
    if (installNotice) {
        installNotice->vtable = InstallNotice_vtable;
        installNotice->done = 1;
        Surface_Dtor(((char *)&installNotice->surface), 2);
        Task_Dtor(installNotice, 0);
        if (flag & 1)
            Mem_Free(installNotice);
    }
}
