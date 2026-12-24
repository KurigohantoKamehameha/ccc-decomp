#include "game/demo_scene_funcs.h"

extern "C" void *g_DemoScene;

void DemoScene_Open(void)
{
    if (g_DemoScene)
        DemoScene_StartWait((DemoScene *)g_DemoScene);
}
