#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_SetObjTaken(int arg0, int arg1)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xE39, 1);
}

#ifdef __cplusplus
}
#endif
