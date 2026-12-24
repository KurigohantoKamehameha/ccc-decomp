#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetRareTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x8E9, 1);
}

#ifdef __cplusplus
}
#endif
