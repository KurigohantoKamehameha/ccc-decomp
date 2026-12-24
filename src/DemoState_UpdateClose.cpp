#include "game/demo_scene_funcs.h"
#include "game/demo_state_funcs.h"

int DemoState_UpdateClose(void)
{
    int r0 = DemoScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Destroy();
    return 0x1;
}
