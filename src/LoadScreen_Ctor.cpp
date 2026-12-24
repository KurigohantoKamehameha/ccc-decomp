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

void *LoadScreen_Ctor(LoadScreen *screen)
{
    List_Init(screen, 0);
    screen->vtable = &LoadScreen_vtable;
    screen->f4C = 0;
    screen->f50 = 0;
    return screen;
}

#ifdef __cplusplus
}
#endif
