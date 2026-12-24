#include "game/title_advice.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void LoadScreen_SetMode(int);
void TitleAdvice_Start(TitleAdvice *advice)
{
    advice->f4C = 0;
    advice->f50 = 0xA;
    LoadScreen_SetMode(1);
}

#ifdef __cplusplus
}
#endif
