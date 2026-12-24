#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Tutorial_SetPage(void *, int);
void Task_SetPriority(void *, int);
extern void *g_Tutorial;
extern s32 g_TaskList;
extern M2C_UNK Tutorial_vtable;

void *Tutorial_Ctor(void *arg0, s32 arg1) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &Tutorial_vtable;
    M2C_FIELD(arg0, s32 *, 0x48) = -1;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    g_Tutorial = arg0;
    List_PushBack(g_TaskList, (int)(arg0));
    Task_SetPriority(arg0, 0);
    Tutorial_SetPage(arg0, arg1);
    return arg0;
}

#ifdef __cplusplus
}
#endif
