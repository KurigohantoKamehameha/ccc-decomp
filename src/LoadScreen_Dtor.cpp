#include "game/load_screen.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/load_screen_globals.h"

void LoadScreen_Dtor(LoadScreen *screen, int f)
{
    if (screen) {
        screen->vtable = LoadScreen_vtable;
        Task_Dtor((Task *)screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}
