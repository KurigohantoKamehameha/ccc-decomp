#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_SetPartNamed(void *, s32, M2C_UNK *);
extern s32 D_08A28FDC;
extern M2C_UNK D_1300007;
extern M2C_UNK D_1300008;

void func_088A86F8(void *arg0) {
    void *temp_a1;

    temp_a1 = ((void *)((s8 *)arg0 + 0x2A0));
    if (M2C_FIELD(arg0, s32 *, 0xDCC) == 0) {
        Layout_SetPartNamed(temp_a1, D_08A28FDC, &D_1300007);
        return;
    }
    Layout_SetPartNamed(temp_a1, D_08A28FDC, &D_1300008);
}

#ifdef __cplusplus
}
#endif
