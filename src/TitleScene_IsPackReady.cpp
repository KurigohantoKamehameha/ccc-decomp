#include "game/scenes.h"

extern "C" int Pak_PendingCount();

extern "C" int TitleScene_IsPackReady(TitleScene *titleScene)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return 0;
    }
    titleScene->step = 0;
    return 0x1;
}
