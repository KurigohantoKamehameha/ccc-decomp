#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetDoor(int arg0, int enabled)
{
    int var_s1;

    if (g_GameState.area != 0x6E) {
        var_s1 = (Area_GetFloor(g_GameState.area) * 0xA) + arg0 + 0x12D6;
    } else {
        var_s1 = arg0 + 0x13EA;
    }
    Flag_Set(var_s1, enabled);
}

#ifdef __cplusplus
}
#endif
