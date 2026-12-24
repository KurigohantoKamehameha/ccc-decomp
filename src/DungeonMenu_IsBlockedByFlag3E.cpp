#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK D_10003;

s32 DungeonMenu_IsBlockedByFlag3E(s32 arg0, s32 arg1)
{
    if ((((arg0 << 0x10) | arg1) == &D_10003) && (Flag_Get(0x3E) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
