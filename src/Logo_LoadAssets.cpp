#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Logo_Update(s32);
extern M2C_UNK s_interface_logo_0000_txb;
extern s32 g_Logo;

void Logo_LoadAssets(void) {
    s32 temp_v0;
    s32 var_s1;

    if (g_Logo == 0) {
        TexBank_Load(&s_interface_logo_0000_txb, 0x195, 0);
        var_s1 = 0;
        temp_v0 = (s32)(Mem_New(0xC0));
        if (temp_v0 != 0) {
            Logo_Update(temp_v0);
            var_s1 = temp_v0;
        }
        g_Logo = var_s1;
    }
}

#ifdef __cplusplus
}
#endif
