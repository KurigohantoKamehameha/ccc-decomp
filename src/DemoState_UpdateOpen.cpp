#include "game/demo_scene_funcs.h"
#include "game/demo_state_funcs.h"

int DemoState_UpdateOpen(int a, int b, int c, int d)
{
    if (DemoScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}
