typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK EffectHandle_Free(s32);
M2C_UNK EffectPack_ReleaseIfUnused(void *);
M2C_UNK EffectRef_Clear(void *);
M2C_UNK Effect_FreeTracks(void *);

void Effect_Release(void *arg0) {
    u16 temp_a0;
    void *temp_s1;

    EffectHandle_Free(M2C_FIELD(arg0, s32 *, 0x100));
    M2C_FIELD(arg0, s32 *, 0x100) = 0;
    EffectHandle_Free(M2C_FIELD(arg0, s32 *, 0xFC));
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    EffectHandle_Free(M2C_FIELD(arg0, s32 *, 0xF8));
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_s1 = M2C_FIELD(arg0, void **, 8);
        if ((s32) M2C_FIELD(arg0, u8 *, 0xD2) > 0) {
            Effect_FreeTracks(arg0);
        }
        temp_a0 = M2C_FIELD(temp_s1, u16 *, 0x1C);
        if ((s32) temp_a0 > 0) {
            M2C_FIELD(temp_s1, u16 *, 0x1C) = (u16) (temp_a0 - 1);
        }
        EffectPack_ReleaseIfUnused(temp_s1);
        EffectRef_Clear(arg0);
    }
}

#ifdef __cplusplus
}
#endif
