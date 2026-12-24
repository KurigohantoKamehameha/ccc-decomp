#include "game/funcs.h"
#include "game/if_model.h"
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

void *IfModel_Ctor(IfModel *model, s32 index, s32 arg2, s32 arg3)
{
    List_Init(model, 0);
    model->vtable = &IfModel_vtable;
    model->f48 = 0;
    model->f54 = arg2;
    model->f58 = arg3;
    List_PushBack(g_TaskList, (int)(model));
    IfModel_BeginLoad(model, index);
    g_IfModel = model;
    return model;
}

#ifdef __cplusplus
}
#endif
