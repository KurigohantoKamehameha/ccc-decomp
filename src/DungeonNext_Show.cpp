#include "game/layout.h"

#ifdef __cplusplus
extern "C" {
#endif
int Layout_PlayMotion(Layout *, int, int, int);
int Layout_ClearFlags(Layout *, int);
extern int g_LayoutHidden;

void DungeonNext_Show(void *arg0)
{
    int temp_s1;

    temp_s1 = ((void *)((signed char *)arg0 + 0x50));
    Layout_ClearFlags(temp_s1, g_LayoutHidden);
    Layout_PlayMotion(temp_s1, 0x12, 1, 0);
    (*(signed char *)((char *)arg0 + 0xC4)) = 1;
}

#ifdef __cplusplus
}
#endif
