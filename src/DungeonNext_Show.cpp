#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_PlayMotion(Layout *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Layout_ClearFlags(Layout *, s32);
extern s32 g_LayoutHidden;

void DungeonNext_Show(void *arg0) {
    s32 temp_s1;

    temp_s1 = ((void *)((s8 *)arg0 + 0x50));
    Layout_ClearFlags(temp_s1, g_LayoutHidden);
    Layout_PlayMotion(temp_s1, 0x12, 1, 0);
    M2C_FIELD(arg0, s8 *, 0xC4) = 1;
}

#ifdef __cplusplus
}
#endif
