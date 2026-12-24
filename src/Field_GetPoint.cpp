#include "game/funcs.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 FieldScene_GetPoint(s32, s32, M2C_UNK);

s32 Field_GetPoint(s32 arg0, M2C_UNK arg1)
{
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_GetPoint(temp_v0, arg0, arg1);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
