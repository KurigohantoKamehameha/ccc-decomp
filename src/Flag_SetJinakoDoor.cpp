#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_SetJinakoDoor(int arg0, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D, enabled);
}

#ifdef __cplusplus
}
#endif
