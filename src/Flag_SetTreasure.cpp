#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xA79, 1);
}

#ifdef __cplusplus
}
#endif
