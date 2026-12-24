#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

int TitleScene_UpdateClose(void)
{
    if (g_TitleScene)
        return TitleScene_IsReleased(g_TitleScene);
    return 0;
}
