#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Chara_GetSkill(s32, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Battle_StartSkill(s8 *, M2C_UNK, s32);
extern M2C_UNK D_98967F;

void Battle_StartPlayerHougu(s8 *battle)
{
    Var_AddClamp(0x29, 1, 0, (int)(&D_98967F));
    Battle_StartSkill(battle, 0, Chara_GetSkill(*M2C_FIELD(battle, s32 **, 0xF4), 0xA, 1, 0));
}

#ifdef __cplusplus
}
#endif
