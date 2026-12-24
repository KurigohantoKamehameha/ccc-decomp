#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetObjTaken(int arg0, int arg1)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xE39, 1);
}

#ifdef __cplusplus
}
#endif
