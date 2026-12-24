#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"

void DemoScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_DemoScene)
        DemoScene_Release(g_DemoScene);
}
