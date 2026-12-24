#include "game/funcs.h"
#include "game/load_screen.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK LoadScreen_vtable;

void *LoadScreen_Ctor(LoadScreen *arg0) {
    List_Init(arg0, 0);
    arg0->vtable = &LoadScreen_vtable;
    arg0->f4C = 0;
    arg0->f50 = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
