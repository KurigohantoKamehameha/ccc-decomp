#include "game/title_scene_funcs.h"
#include "game/title_state_funcs.h"

int TitleState_Open(void)
{
    int r0 = TitleScene_Create();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Open();
    return 0x1;
}
