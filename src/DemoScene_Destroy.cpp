#include "game/task.h"
#include "game/demo_scene_funcs.h"
extern "C" Task *g_DemoScene;

void DemoScene_Destroy(void)
{
    if (g_DemoScene) {
        delete g_DemoScene;
        g_DemoScene = 0;
    }
}
