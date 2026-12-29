#include "game/day_funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif

void Day_Advance(void)
{
    g_Save.chapter++;
    g_GameState.nextArea = -1;
    g_GameState.flags |= 0x4000200;
}

#ifdef __cplusplus
}
#endif
