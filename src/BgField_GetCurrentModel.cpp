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

#ifdef __cplusplus
extern "C" {
#endif
s32 BgField_GetModel(s32, s32);

s32 BgField_GetCurrentModel(s32 arg0)
{
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_GetModel(temp_v0, arg0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
