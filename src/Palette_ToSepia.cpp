typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
int Palette_GetColorCount(int);
M2C_UNK Palette_ColorToSepia(s32, s32, s32, s32);

void Palette_ToSepia(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_s3;

    temp_v0 = Palette_GetColorCount(arg0);
    var_s3 = 0;
    if (var_s3 < temp_v0) {
        do {
            Palette_ColorToSepia(arg0, arg1, arg2, var_s3);
            var_s3 += 1;
        } while (var_s3 < temp_v0);
    }
}

#ifdef __cplusplus
}
#endif
