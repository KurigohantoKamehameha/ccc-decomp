#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 Area_GetSaveIndex();

void Flag_SetShieldInArea(M2C_UNK arg0, s32 arg1, M2C_UNK enabled)
{
    Flag_Set((Area_GetSaveIndex() * 0xA) + arg1 + 0x1019, enabled);
}

#ifdef __cplusplus
}
#endif
