#include "game/funcs.h"
#include "game/layout.h"
#include "game/progress.h"
extern "C" char Progress_vtable[1];
extern "C" void ProgressState_Dtor(void *, int);

extern "C" void Progress_Dtor(struct Progress *progress, int f)
{
    if (progress) {
        progress->vtable = Progress_vtable;
        ProgressState_Dtor(((char *)&progress->state), 2);
        Layout_Delete((int)(&progress->layout), 2);
        Task_Dtor(progress, 0);
        if (f & 1)
            Mem_Free(progress);
    }
}
