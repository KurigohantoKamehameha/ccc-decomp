#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_Draw(Layout *);
s32 EventUI_IsState(s32, M2C_UNK *);
extern M2C_UNK D_089B52B0;
extern M2C_UNK D_089B52B8;
extern M2C_UNK D_089B52C0;

void func_08878700(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0xB0;
    if ((EventUI_IsState(temp_s1, &D_089B52B0) != 0) || (EventUI_IsState(temp_s1, &D_089B52B8) != 0) || (EventUI_IsState(temp_s1, &D_089B52C0) != 0)) {
        Layout_Draw((Layout *)(arg0 + 0x50));
    }
}

#ifdef __cplusplus
}
#endif
