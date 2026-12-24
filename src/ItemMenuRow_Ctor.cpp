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

#ifdef __cplusplus
extern "C" {
#endif
s32 ItemMenuRow_Ctor(s32 arg0)
{
    Surface_Ctor((void *)arg0);
    Surface_Ctor((void *)(arg0 + 0x50));
    Surface_Ctor((void *)(arg0 + 0xA0));
    Surface_Ctor((void *)(arg0 + 0xF0));
    return arg0;
}

#ifdef __cplusplus
}
#endif
