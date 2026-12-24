#include "game/title_funcs.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

void TitleScene_Open(void)
{
    if (g_TitleScene)
        Title_RequestPack();
}
