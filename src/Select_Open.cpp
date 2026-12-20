#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Select_Ctor(s32);
M2C_UNK Select_CreateMob(s32);
extern s32 D_08A29524;

void Select_Open(void) {
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0;
    temp_v0 = (s32)(Mem_New(0xC0));
    if (temp_v0 != 0) {
        Select_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    D_08A29524 = var_s1;
    Select_CreateMob(var_s1);
}

#ifdef __cplusplus
}
#endif
