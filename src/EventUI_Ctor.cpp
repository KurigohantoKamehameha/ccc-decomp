#include "game/funcs.h"
#include "game/layout.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * Layout_Init(void *);
void Task_SetPriority(void *, int);
void * EventUIState_Ctor(void *);
extern s32 g_TaskList;
extern M2C_UNK EventUI_vtable;

void *EventUI_Ctor(void *arg0) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &EventUI_vtable;
    Layout_Init(((void *)((s8 *)arg0 + 0x50)));
    EventUIState_Ctor(((void *)((s8 *)arg0 + 0xB0)));
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s8 *, 0xD4) = 0;
    List_PushBack(g_TaskList, (int)(arg0));
    Task_SetPriority(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
