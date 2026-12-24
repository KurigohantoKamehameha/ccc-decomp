#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_SurfaceHidden;
extern s32 g_LayoutHidden;

void TimeIcon_HideNow(s32 arg0)
{
    u32 var_a2;
    void *var_a1;

    Layout_SetFlags((Layout *)(arg0 + 0x50), g_LayoutHidden);
    var_a2 = 0;
    var_a1 = arg0 + 0xB0;
    do {
        var_a2 += 1;
        M2C_FIELD(var_a1, s32 *, 0x34) = (s32) (M2C_FIELD(var_a1, s32 *, 0x34) | g_SurfaceHidden);
        var_a1 += 0x50;
    } while (var_a2 < 3U);
}

#ifdef __cplusplus
}
#endif
