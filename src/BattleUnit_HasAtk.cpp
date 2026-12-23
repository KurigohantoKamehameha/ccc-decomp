typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleUnit_GetAtkId();

s32 BattleUnit_HasAtk(void) {
    s32 var_s0;

    var_s0 = 0;
    if (BattleUnit_GetAtkId() != -1) {
        var_s0 = 1;
    }
    return var_s0;
}

#ifdef __cplusplus
}
#endif
