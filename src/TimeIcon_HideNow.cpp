#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_SurfaceHidden;
extern int g_LayoutHidden;

void TimeIcon_HideNow(int arg0)
{
    unsigned int var_a2;
    void *var_a1;

    Layout_SetFlags((Layout *)(arg0 + 0x50), g_LayoutHidden);
    var_a2 = 0;
    var_a1 = arg0 + 0xB0;
    do {
        var_a2 += 1;
        (*(int *)((char *)var_a1 + 0x34)) = (int) ((*(int *)((char *)var_a1 + 0x34)) | g_SurfaceHidden);
        var_a1 += 0x50;
    } while (var_a2 < 3U);
}

#ifdef __cplusplus
}
#endif
