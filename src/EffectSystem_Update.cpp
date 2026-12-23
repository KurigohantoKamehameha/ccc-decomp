typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK ScreenBreak_Update();
s32 EffectLists_GetCount(s32, s32);
M2C_UNK EffectLists_Update(f32);
extern s32 D_08AF0CE0;

void EffectSystem_Update(f32 arg0) {
    s32 temp_a0;
    s32 temp_a1;

    if (!(D_08AF0CE0 & 0x40) && ((temp_a1 = D_08AF0CE0 & 4, temp_a0 = D_08AF0CE0 & 8, (temp_a1 != 0)) || (temp_a0 != 0)) && (EffectLists_GetCount(temp_a0, temp_a1) != 0)) {
        EffectLists_Update(arg0);
    }
    ScreenBreak_Update();
}

#ifdef __cplusplus
}
#endif
