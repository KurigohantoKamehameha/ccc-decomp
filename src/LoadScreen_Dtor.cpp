#include "game/funcs.h"
#include "game/load_screen.h"
extern "C" char LoadScreen_vtable[1];

extern "C" void LoadScreen_Dtor(struct LoadScreen *screen, int f)
{
    if (screen) {
        screen->vtable = LoadScreen_vtable;
        Task_Dtor(screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}
