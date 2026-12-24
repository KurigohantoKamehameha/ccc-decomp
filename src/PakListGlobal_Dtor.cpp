#include "game/funcs.h"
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

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK ListLink_Dtor(s32, M2C_UNK);

void PakListGlobal_Dtor(s32 arg0, s32 arg1)
{
    if (arg0 != 0) {
        ListLink_Dtor(arg0, 0);
        if (arg1 & 1) {
            Heap_FreeOrFail(Heap_Get(3), (void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
