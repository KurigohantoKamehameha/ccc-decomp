#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_GetSaveIndex();

void Flag_SetShieldInArea(int arg0, int arg1, int enabled)
{
    Flag_Set((Area_GetSaveIndex() * 0xA) + arg1 + 0x1019, enabled);
}

#ifdef __cplusplus
}
#endif
