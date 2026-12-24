#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Flag_GetJinakoDoor(int arg0)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D);
}

#ifdef __cplusplus
}
#endif
