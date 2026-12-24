#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * PopupDialog_Ctor(void *);
void Task_SetPriority(void *, int);
extern s32 g_RootTask;
extern M2C_UNK FieldDialog_vtable;

void *FieldDialog_Ctor(void *arg0) {
    Task_Ctor(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &FieldDialog_vtable;
    PopupDialog_Ctor(((void *)((s8 *)arg0 + 0x50)));
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 4);
    return arg0;
}

#ifdef __cplusplus
}
#endif
