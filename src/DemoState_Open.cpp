#include "game/demo_scene_funcs.h"
#include "game/demo_state_funcs.h"

int DemoState_Open(void)
{
    int r0 = DemoScene_Create();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Open();
    return 0x1;
}
