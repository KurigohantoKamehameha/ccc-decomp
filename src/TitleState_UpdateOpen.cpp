#include "game/title_scene_funcs.h"
#include "game/title_state_funcs.h"

int TitleState_UpdateOpen(int a, int b, int c, int d)
{
    if (TitleScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}
