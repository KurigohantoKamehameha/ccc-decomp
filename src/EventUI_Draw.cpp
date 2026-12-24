#include "game/layout.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_Draw(Layout *);
s32 EventUI_IsState(s32, M2C_UNK *);
extern M2C_UNK EventUI_UpdateOpen_method;
extern M2C_UNK EventUI_UpdateMain_method;
extern M2C_UNK EventUI_UpdateClose_method;

void EventUI_Draw(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0xB0;
    if ((EventUI_IsState(temp_s1, &EventUI_UpdateOpen_method) != 0) || (EventUI_IsState(temp_s1, &EventUI_UpdateMain_method) != 0) || (EventUI_IsState(temp_s1, &EventUI_UpdateClose_method) != 0)) {
        Layout_Draw((Layout *)(arg0 + 0x50));
    }
}

#ifdef __cplusplus
}
#endif
