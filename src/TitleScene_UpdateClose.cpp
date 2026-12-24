#include "game/title_scene_funcs.h"

extern "C" void *g_TitleScene;

int TitleScene_UpdateClose(void)
{
    if (g_TitleScene)
        return TitleScene_IsReleased(g_TitleScene);
    return 0;
}
