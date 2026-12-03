typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 strlen(M2C_UNK *);
s32 strncmp(s32, M2C_UNK *, s32);
extern M2C_UNK D_089BDA90;

s32 FieldObj_IsSwitch(s32 arg0) {
    if ((arg0 != 0) && (strncmp(arg0 + 0x120, &D_089BDA90, strlen(&D_089BDA90)) == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
