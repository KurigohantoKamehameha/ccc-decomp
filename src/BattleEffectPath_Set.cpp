typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK BattleEffectPath_Clear(s32, s32);
M2C_UNK memcpy(s32, s32, u32);
u32 strlen(s32);

s32 BattleEffectPath_Set(s32 entry, s32 arg1, s32 arg2)
{
    s32 temp_a1;
    u32 temp_a0;
    u32 temp_s3;
    u32 temp_s4;

    if ((arg1 != 0) && (arg2 != 0)) {
        temp_s4 = strlen(arg1);
        temp_s3 = strlen(arg2);
        temp_a1 = temp_s4 < 0x40U;
        temp_a0 = temp_s3 + temp_s4;
        if ((temp_a1 != 0) && (temp_a0 < 0x40U)) {
            BattleEffectPath_Clear(entry, temp_a1);
            memcpy(entry, arg1, temp_s4);
            memcpy(entry + 0x40, arg1, temp_s4);
            memcpy(entry + temp_s4 + 0x40, arg2, temp_s3);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
