#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088B11F8(s32);
M2C_UNK func_088B1630(s32);
M2C_UNK func_088B18F0(s32);
M2C_UNK StatusMenu_DrawProfile(s32);
M2C_UNK func_088B3518(s32);
M2C_UNK func_088B40AC(s32);
M2C_UNK Layout_Draw(Layout *);
s32 StatusMenu_IsState(s32, M2C_UNK *);
extern M2C_UNK D_089BACC8;
extern M2C_UNK D_089BACD0;
extern M2C_UNK D_089BACD8;

void StatusMenu_Draw(s32 arg0) {
    s32 temp_s1;

    Layout_Draw((Layout *)(arg0 + 0x50));
    temp_s1 = arg0 + 0xF8C;
    if ((StatusMenu_IsState(temp_s1, &D_089BACD0) != 0) || (StatusMenu_IsState(temp_s1, &D_089BACC8) != 0) || (StatusMenu_IsState(temp_s1, &D_089BACD8) != 0)) {
        StatusMenu_DrawProfile(arg0);
        func_088B3518(arg0);
        func_088B40AC(arg0);
        func_088B11F8(arg0 + 0xB0);
        func_088B1630(arg0 + 0x360);
        func_088B18F0(arg0 + 0xB10);
    }
}

#ifdef __cplusplus
}
#endif
