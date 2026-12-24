#include "game/task.h"
extern "C" Task *g_DemoScene;

extern "C" void DemoScene_Destroy(void)
{
    if (g_DemoScene) {
        delete g_DemoScene;
        g_DemoScene = 0;
    }
}
