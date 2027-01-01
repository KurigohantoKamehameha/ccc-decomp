#include "game/addr.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void func_089748D0(void *, int);
void func_08981110(void *);
int func_08981948(void *);
int func_0898295C(Addr);
void func_08974A78(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x14) == 0) {

    } else {
        func_0898295C((Addr) ((s8 *)arg0 + 0xD4));
        func_089748D0(arg0, 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x1C) == 0) {

    } else {
        func_08981948((s8 *)arg0 + 0x11C);
        func_089748D0(arg0, 2);
    }
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {

    } else {
        func_08981110((s8 *)arg0 + 0xC8);
        func_089748D0(arg0, 0);
        if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
            func_089748D0(arg0, 0);
        }
    }
}

#ifdef __cplusplus
}
#endif
