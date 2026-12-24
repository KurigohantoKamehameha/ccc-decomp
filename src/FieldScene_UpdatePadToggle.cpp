#include "game/pad.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Ui_AreAllDone();
M2C_UNK FieldScene_ClearPadToggle(void *);

void FieldScene_UpdatePadToggle(void *arg0) {
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[1].pressed == 0) & 0xFF) {
            M2C_FIELD(arg0, u8 *, 0x1F1) = (u8) (M2C_FIELD(arg0, u8 *, 0x1F1) == 0);
        }
    } else {
        FieldScene_ClearPadToggle(arg0);
    }
}

#ifdef __cplusplus
}
#endif
