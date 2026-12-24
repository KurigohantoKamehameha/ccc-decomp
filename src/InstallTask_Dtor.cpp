#include "game/install_task.h"
#include "game/funcs.h"

extern "C" char InstallTask_vtable[];
extern "C" void Install_Dtor(Install *, int);

extern "C" void InstallTask_Dtor(InstallTask *w, int flag)
{
    if (w) {
        w->vtable = InstallTask_vtable;
        Install_Dtor(&w->install, 2);
        Task_Dtor(w, 0);
        if (flag & 1)
            Mem_Free(w);
    }
}
