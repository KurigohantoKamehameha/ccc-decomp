#include "game/title_scene_funcs.h"
#include "game/title_state_funcs.h"

int TitleState_UpdateClose(void)
{
    int r0 = TitleScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Destroy();
    return 0x1;
}
