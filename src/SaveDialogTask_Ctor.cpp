#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * SaveDialog_Ctor(void *);
extern M2C_UNK SaveDialogTask_vtable;

void *SaveDialogTask_Ctor(void *arg0) {
    Task_Ctor(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &SaveDialogTask_vtable;
    SaveDialog_Ctor(((void *)((s8 *)arg0 + 0x48)));
    M2C_FIELD(arg0, s8 *, 0x690) = 0;
    M2C_FIELD(arg0, s32 *, 0x68C) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
