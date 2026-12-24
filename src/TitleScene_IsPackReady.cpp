#include "game/scenes.h"
#include "game/title_scene_funcs.h"

extern "C" int Pak_PendingCount();

int TitleScene_IsPackReady(TitleScene *titleScene)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return 0;
    }
    titleScene->step = 0;
    return 0x1;
}
