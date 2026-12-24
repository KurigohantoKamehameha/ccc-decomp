#include "game/field_scene_funcs.h"
#include "game/field_state_funcs.h"

int FieldState_UpdateClose(int a, int b, int c, int d)
{
    if (FieldScene_UpdateClose(a, b, c, d))
        return 1;
    return 0;
}
