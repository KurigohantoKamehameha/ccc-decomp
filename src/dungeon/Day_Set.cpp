#include "game/save.h"
#include "game/day_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Day_Set(int day)
{
    g_Save.chapter = day;
    g_GameState.nextArea = -1;
    g_GameState.flags |= 0x4000200;
}

#ifdef __cplusplus
}
#endif
