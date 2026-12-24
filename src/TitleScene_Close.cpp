#include "game/title_funcs.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

void TitleScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        Title_ReleasePack();
}
