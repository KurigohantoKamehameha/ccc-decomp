#include "game/chara_rotation_list.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK CharaRotationList_vtable;

void *CharaRotationList_Ctor(CharaRotationList *list)
{
    list->vtable = &CharaRotationList_vtable;
    list->entries = 0;
    list->count = 0;
    list->active = 1;
    return list;
}

#ifdef __cplusplus
}
#endif
