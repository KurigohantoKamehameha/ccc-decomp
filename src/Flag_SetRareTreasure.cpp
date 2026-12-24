#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_SetRareTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x8E9, 1);
}

#ifdef __cplusplus
}
#endif
