#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Flag_GetTreasure(int arg0)
{
    int temp_a0;

    temp_a0 = Area_GetSaveIndex(g_GameState.area);
    if (arg0 != -1) {
        return Flag_Get((temp_a0 << 5) + arg0 + 0xA79);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
