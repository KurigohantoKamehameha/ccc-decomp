#include "game/task.h"
extern "C" Task *g_TitleScene;

extern "C" void TitleScene_Destroy(void)
{
    if (g_TitleScene) {
        delete g_TitleScene;
        g_TitleScene = 0;
    }
}
