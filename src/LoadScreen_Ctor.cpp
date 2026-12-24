#include "game/load_screen.h"
#include "game/load_screen_funcs.h"
#include "game/task_funcs.h"
#include "game/load_screen_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *LoadScreen_Ctor(LoadScreen *screen)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = &LoadScreen_vtable;
    screen->flags = 0;
    screen->ticks = 0;
    return screen;
}

#ifdef __cplusplus
}
#endif
