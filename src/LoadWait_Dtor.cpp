#include "game/scenes.h"
#include "game/load_wait_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char LoadWait_vtable[1];

void LoadWait_Dtor(LoadWait *loadWait, int f)
{
    if (loadWait) {
        loadWait->vtable = LoadWait_vtable;
        Task_Dtor((Task *)loadWait, 0);
        if (f & 1)
            Mem_Free(loadWait);
    }
}
