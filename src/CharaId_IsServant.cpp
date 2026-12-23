typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 CharaId_IsServant(s32 arg0) {
    if ((arg0 == 0x11) || (arg0 == 0x12) || (arg0 == 0x13) || (arg0 == 0x14)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
