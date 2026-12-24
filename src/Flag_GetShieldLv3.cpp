#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Flag_GetShieldLv3(int arg0)
{
    return Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x10E1);
}

#ifdef __cplusplus
}
#endif
