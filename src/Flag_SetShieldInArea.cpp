#include "game/area_funcs.h"
#include "game/flag_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Flag_SetShieldInArea(int arg0, int arg1, int enabled)
{
    Flag_Set((Area_GetSaveIndex(arg0) * 0xA) + arg1 + 0x1019, enabled);
}

#ifdef __cplusplus
}
#endif
