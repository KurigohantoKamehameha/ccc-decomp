#include "game/save.h"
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

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Item_GetIconImage(s32, s32);
M2C_UNK PopupDialog_SetText(s32, M2C_UNK, M2C_UNK);
M2C_UNK PopupDialog_SetNoPause(s32, M2C_UNK);
M2C_UNK PopupDialog_SetMode(s32, M2C_UNK);
s32 Text_GetNumberVar(M2C_UNK);

void FieldDialog_OpenItem(void *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3)
{
    s32 temp_s1;
    s32 temp_s3;

    temp_s3 = (s32)(void *)((s8 *)arg0 + 0x50);
    PopupDialog_SetNoPause(temp_s3, arg2);
    PopupDialog_SetMode(temp_s3, arg3);
    PopupDialog_SetText(temp_s3, arg1, 0);
    temp_s1 = Text_GetNumberVar(0);
    M2C_FIELD(arg0, s32 *, 0x168) = Item_GetIconImage(temp_s1, Text_GetNumberVar(1));
    M2C_FIELD(arg0, s32 *, 0x16C) = -1;
    g_GameState.flags = (s32)(g_GameState.flags | 0x100000);
}

#ifdef __cplusplus
}
#endif
