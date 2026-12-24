#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex(int);

void Flag_SetShieldLv1(int arg0, int enabled)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019, enabled);
}

#ifdef __cplusplus
}
#endif
