#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * PopupDialog_CtorEx(void *, int, int);
extern M2C_UNK GameOver_vtable;

void *GameOver_Ctor(void *arg0) {
    List_Init(arg0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x44) = &GameOver_vtable;
    PopupDialog_CtorEx(((void *)((s8 *)arg0 + 0x70)), 3, 1);
    FileBuf_Ctor(((void *)((s8 *)arg0 + 0x1A0)));
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
