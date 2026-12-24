#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Flag_GetSwitch(int arg0)
{
    int var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    return Flag_Get(var_a0);
}

#ifdef __cplusplus
}
#endif
