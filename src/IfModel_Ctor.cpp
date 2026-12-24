#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void IfModel_BeginLoad(void *, int);
extern void *g_IfModel;
extern s32 g_TaskList;
extern M2C_UNK IfModel_vtable;

void *IfModel_Ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &IfModel_vtable;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = arg2;
    M2C_FIELD(arg0, s32 *, 0x58) = arg3;
    List_PushBack(g_TaskList, (int)(arg0));
    IfModel_BeginLoad(arg0, arg1);
    g_IfModel = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
