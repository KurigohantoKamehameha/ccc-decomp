#include "game/task.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

void TitleScene_Destroy(void)
{
    if (((Task *)g_TitleScene)) {
        delete ((Task *)g_TitleScene);
        g_TitleScene = 0;
    }
}
