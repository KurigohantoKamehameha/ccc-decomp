#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetSwitch(int arg0, int enabled)
{
    int var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    Flag_Set(var_a0, enabled);
}

#ifdef __cplusplus
}
#endif
