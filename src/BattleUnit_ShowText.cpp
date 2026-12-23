typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 Battle_GetHud();
M2C_UNK BattleHud_ShowText(s32, M2C_UNK, M2C_UNK);
s32 BattleUnit_CheckCond(M2C_UNK, M2C_UNK);

s32 BattleUnit_ShowText(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_v0;

    if (BattleUnit_CheckCond(arg0, arg3) != 0) {
        temp_v0 = Battle_GetHud();
        if (temp_v0 != 0) {
            BattleHud_ShowText(temp_v0, arg1, arg2);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
