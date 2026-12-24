#include "game/day_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_Save;
extern int g_GameState;
extern int D_4000200;

void Day_Advance(void)
{
    (*(int *)((char *)(&g_Save) + 0x68)) = (int)((*(int *)((char *)(&g_Save) + 0x68)) + 1);
    (*(int *)((char *)(&g_GameState) + 8)) = -1;
    (*(int *)((char *)(&g_GameState) + 4)) = (int)((*(int *)((char *)(&g_GameState) + 4)) | (int)&D_4000200);
}

#ifdef __cplusplus
}
#endif
