#include "game/title_scene_funcs.h"

extern "C" void *g_TitleScene;

int TitleScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        return TitleScene_IsPackReady((TitleScene *)g_TitleScene);
    return 0;
}
