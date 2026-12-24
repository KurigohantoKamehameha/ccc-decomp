#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK StatusMenu_DrawPlayerPanel(s32);
M2C_UNK StatusMenu_DrawServantPanel(s32);
M2C_UNK StatusMenu_DrawExtraPanel(s32);
M2C_UNK StatusMenu_DrawProfile(s32);
M2C_UNK StatusMenu_DrawServantProfile(s32);
M2C_UNK StatusMenu_DrawExtraProfile(s32);
M2C_UNK Layout_Draw(Layout *);
s32 StatusMenu_IsState(s32, M2C_UNK *);
extern M2C_UNK StatusMenu_UpdateMain_method;
extern M2C_UNK StatusMenu_UpdateOpen_method;
extern M2C_UNK StatusMenu_UpdateClose_method;

void StatusMenu_Draw(s32 arg0) {
    s32 temp_s1;

    Layout_Draw((Layout *)(arg0 + 0x50));
    temp_s1 = arg0 + 0xF8C;
    if ((StatusMenu_IsState(temp_s1, &StatusMenu_UpdateOpen_method) != 0) || (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateMain_method) != 0) || (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateClose_method) != 0)) {
        StatusMenu_DrawProfile(arg0);
        StatusMenu_DrawServantProfile(arg0);
        StatusMenu_DrawExtraProfile(arg0);
        StatusMenu_DrawPlayerPanel(arg0 + 0xB0);
        StatusMenu_DrawServantPanel(arg0 + 0x360);
        StatusMenu_DrawExtraPanel(arg0 + 0xB10);
    }
}

#ifdef __cplusplus
}
#endif
