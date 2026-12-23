#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void NameEntry_MoveFamilyNameCursorLeft(void *arg0) {
    s32 temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x328) >= 0) {
        Se_Play(0xA);
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x328) - 1;
        M2C_FIELD(arg0, s32 *, 0x328) = temp_a0;
        if (temp_a0 < 0) {
            M2C_FIELD(arg0, s32 *, 0x328) = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
