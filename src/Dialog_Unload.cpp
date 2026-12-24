#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_DialogText;
extern s32 g_DialogTextSize;

void Dialog_Unload(void) {
    FileRef_Free(&g_DialogText);
    g_DialogText = 0;
    g_DialogTextSize = 0;
    ResTable_Remove(0x41E);
    LayoutRes_Unload(0x41E);
}

#ifdef __cplusplus
}
#endif
