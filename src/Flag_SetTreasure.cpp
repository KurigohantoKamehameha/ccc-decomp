#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_SetTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xA79, 1);
}

#ifdef __cplusplus
}
#endif
