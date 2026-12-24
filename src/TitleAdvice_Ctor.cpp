#include "game/funcs.h"
#include "game/title_advice.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void TitleAdvice_Start(void *);
extern void *g_TitleAdvice;
extern s32 g_TaskList;
extern M2C_UNK TitleAdvice_vtable;

void *TitleAdvice_Ctor(TitleAdvice *advice)
{
    List_Init(advice, 0);
    advice->vtable = &TitleAdvice_vtable;
    advice->f48 = 0;
    advice->f54 = 0;
    List_PushBack(g_TaskList, (int)(advice));
    TitleAdvice_Start(advice);
    g_TitleAdvice = advice;
    return advice;
}

#ifdef __cplusplus
}
#endif
