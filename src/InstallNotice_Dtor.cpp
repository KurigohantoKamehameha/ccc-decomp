#include "game/install_notice.h"
#include "game/install_notice_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/install_notice_globals.h"

void InstallNotice_Dtor(InstallNotice *installNotice, int flag)
{
    if (installNotice) {
        installNotice->vtable = InstallNotice_vtable;
        installNotice->done = 1;
        Surface_Dtor(&installNotice->surface, 2);
        Task_Dtor((Task *)installNotice, 0);
        if (flag & 1)
            Mem_Free(installNotice);
    }
}
