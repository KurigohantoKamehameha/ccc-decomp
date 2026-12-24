#include "game/funcs.h"
#include "game/load_screen.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int LoadScreen_vtable;

void *LoadScreen_Ctor(LoadScreen *screen)
{
    List_Init(screen, 0);
    screen->vtable = &LoadScreen_vtable;
    screen->flags = 0;
    screen->ticks = 0;
    return screen;
}

#ifdef __cplusplus
}
#endif
