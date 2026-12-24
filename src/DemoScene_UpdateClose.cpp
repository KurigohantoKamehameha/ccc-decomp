#include "game/demo_scene_funcs.h"

extern "C" void *g_DemoScene;

int DemoScene_UpdateClose(void)
{
    if (g_DemoScene)
        return DemoScene_IsReleased(g_DemoScene);
    return 0;
}
