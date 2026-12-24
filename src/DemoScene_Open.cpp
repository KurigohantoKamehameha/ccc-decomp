#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"

void DemoScene_Open(void)
{
    if (g_DemoScene)
        DemoScene_StartWait((DemoScene *)g_DemoScene);
}
