#include "game/task.h"
#include "game/title_scene_funcs.h"
extern "C" Task *g_TitleScene;

void TitleScene_Destroy(void)
{
    if (g_TitleScene) {
        delete g_TitleScene;
        g_TitleScene = 0;
    }
}
