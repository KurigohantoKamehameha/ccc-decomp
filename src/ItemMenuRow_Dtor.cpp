#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Surface_Dtor(s32, M2C_UNK);

void ItemMenuRow_Dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        Surface_Dtor(arg0 + 0xF0, 2);
        Surface_Dtor(arg0 + 0xA0, 2);
        Surface_Dtor(arg0 + 0x50, 2);
        Surface_Dtor(arg0, 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
