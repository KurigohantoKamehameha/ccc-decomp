typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
f32 EffectTrack_GetMaxLife(s32);
s32 EffectTrackPool_Get(s16);

f32 Effect_GetMaxLife(void *arg0) {
    f32 temp_f0;
    f32 var_f20;
    s32 temp_v0;
    s32 var_s1;
    void *var_s0;

    var_f20 = 0.0f;
    if ((s32) M2C_FIELD(arg0, u8 *, 0xD2) > 0) {
        var_s1 = 0;
        var_s0 = arg0;
        do {
            temp_v0 = EffectTrackPool_Get(M2C_FIELD(var_s0, s16 *, 0x92));
            if (temp_v0 != 0) {
                temp_f0 = EffectTrack_GetMaxLife(temp_v0);
                if (!(temp_f0 <= var_f20)) {
                    var_f20 = temp_f0;
                }
            }
            var_s1 += 1;
            var_s0 += 2;
        } while (var_s1 < 0x20);
    }
    return var_f20;
}

#ifdef __cplusplus
}
#endif
