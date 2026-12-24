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

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void TexBank_SetUseEdram(int);

void Field_SetArea(s32 arg0)
{
    s32 temp_v0;

    if (arg0 != -1) {
        temp_v0 = Field_Get();
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, s32 *, 0x50) = arg0;
            if ((arg0 == 0x20) || (arg0 == 0x21)) {
                TexBank_SetUseEdram(0);
            } else {
                TexBank_SetUseEdram(1);
            }
            M2C_FIELD(temp_v0, s32 *, 0x4C) = 1;
        }
    }
}

#ifdef __cplusplus
}
#endif
