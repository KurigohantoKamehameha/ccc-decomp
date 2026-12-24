#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_GetJinakoDoor(int arg0)
{
    Flag_Get(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D);
}

#ifdef __cplusplus
}
#endif
