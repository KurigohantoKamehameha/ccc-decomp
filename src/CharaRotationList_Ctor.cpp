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

void *CharaRotationList_Ctor(CharaRotationList *arg0) {
    arg0->vtable = &CharaRotationList_vtable;
    arg0->entries = 0;
    arg0->count = 0;
    arg0->active = 1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
