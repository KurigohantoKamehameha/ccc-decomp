#include "game/field_map.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FieldMap_NewModels(void *);
M2C_UNK func_0895BD24(void *);
extern M2C_UNK FieldMap_vtable;

void *FieldMap_Ctor(FieldMap *arg0) {
    arg0->vtable = &FieldMap_vtable;
    arg0->models = 0;
    arg0->script = 0;
    func_0895BD24(((void *)((char *)arg0->bgParams)));
    arg0->fadeLength = -1;
    arg0->fadeTime = 0;
    arg0->fadeFrom = 0;
    arg0->fadeTo = 0;
    arg0->color = 0;
    arg0->extraFile = 0;
    arg0->mapId = -1;
    FieldMap_NewModels(arg0);
    return arg0;
}

#ifdef __cplusplus
}
#endif
