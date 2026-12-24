#include "game/load_screen_funcs.h"
#include "game/load_wait_funcs.h"

void LoadWait_HideScreen(void *arg0)
{
    LoadScreen_SetMode(0);
}
