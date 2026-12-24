#include "game/funcs.h"
#include "game/protos.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void *EventPicture_Ctor(void *arg0)
{
    M2C_FIELD(arg0, s32 *, 0) = -1;
    Surface_Ctor(((void *)((s8 *)arg0 + 0x10)));
    M2C_FIELD(arg0, s32 *, 0x60) = -1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
