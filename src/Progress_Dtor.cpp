#include "game/layout.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/progress_funcs.h"
#include "game/progress_state_funcs.h"
#include "game/task_funcs.h"
extern "C" char Progress_vtable[1];

void Progress_Dtor(Progress *progress, int f)
{
    if (progress) {
        progress->vtable = Progress_vtable;
        ProgressState_Dtor(((char *)&progress->state), 2);
        Layout_Delete(&progress->layout, 2);
        Task_Dtor((Task *)progress, 0);
        if (f & 1)
            Mem_Free(progress);
    }
}
