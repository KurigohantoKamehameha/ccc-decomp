#include "game/task.h"
#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"

void DemoScene_Destroy(void)
{
    if (((Task *)g_DemoScene)) {
        delete ((Task *)g_DemoScene);
        g_DemoScene = 0;
    }
}
