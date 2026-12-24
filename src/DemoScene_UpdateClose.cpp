#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"

int DemoScene_UpdateClose(void)
{
    if (g_DemoScene)
        return DemoScene_IsReleased(g_DemoScene);
    return 0;
}
