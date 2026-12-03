typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_0884C694();
M2C_UNK func_08857E10(s32, M2C_UNK, M2C_UNK);
s32 func_08866618(M2C_UNK, M2C_UNK);

s32 func_0886BE64(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_v0;

    if (func_08866618(arg0, arg3) != 0) {
        temp_v0 = func_0884C694();
        if (temp_v0 != 0) {
            func_08857E10(temp_v0, arg1, arg2);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
