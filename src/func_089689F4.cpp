#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_08967DEC(s32);

s32 func_089689F4(void) {
    s32 temp_v0;

    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        return func_08967DEC(temp_v0);
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
