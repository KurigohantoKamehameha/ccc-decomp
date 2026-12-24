#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_GetShieldLv1(int arg0)
{
    Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019);
}

#ifdef __cplusplus
}
#endif
