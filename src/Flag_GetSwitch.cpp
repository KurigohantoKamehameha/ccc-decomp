#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_GetSwitch(int arg0)
{
    int var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    Flag_Get(var_a0);
}

#ifdef __cplusplus
}
#endif
