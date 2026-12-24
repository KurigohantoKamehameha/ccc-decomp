#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_SurfaceHidden;
extern int g_LayoutHidden;

void TimeIcon_Show(int arg0)
{
    int temp_s1;
    unsigned int var_a2;
    void *var_a1;

    temp_s1 = arg0 + 0x50;
    Layout_ClearFlags(temp_s1, g_LayoutHidden);
    Layout_PlayMotion(temp_s1, 0xC, 1, 0);
    var_a2 = 0;
    var_a1 = arg0 + 0xB0;
    do {
        (*(int *)((char *)var_a1 + 0x34)) = (int) ((*(int *)((char *)var_a1 + 0x34)) & ~g_SurfaceHidden);
        var_a2 += 1;
        var_a1 += 0x50;
    } while (var_a2 < 3U);
}

#ifdef __cplusplus
}
#endif
