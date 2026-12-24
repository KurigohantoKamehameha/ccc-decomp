#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char LoadWait_vtable[1];

extern "C" void LoadWait_Dtor(LoadWait *loadWait, int f)
{
    if (loadWait) {
        loadWait->vtable = LoadWait_vtable;
        Task_Dtor(loadWait, 0);
        if (f & 1)
            Mem_Free(loadWait);
    }
}
