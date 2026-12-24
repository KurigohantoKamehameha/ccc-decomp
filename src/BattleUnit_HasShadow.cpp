typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleUnit_HasShadow(s32 arg0, s32 arg1)
{
    if ((arg0 != 0x1F) || (arg1 == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
