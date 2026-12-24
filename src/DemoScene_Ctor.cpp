#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern s32 g_RootTask;
extern M2C_UNK DemoScene_vtable;

void *DemoScene_Ctor(void *arg0) {
    Task_Ctor(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &DemoScene_vtable;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 0x4C) = 0;
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
