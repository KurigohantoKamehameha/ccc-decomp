#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetJinakoDoor(int arg0, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D, enabled);
}

#ifdef __cplusplus
}
#endif
