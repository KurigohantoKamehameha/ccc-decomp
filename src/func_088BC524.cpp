typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_088BC3FC();
s32 func_088BC424();
s32 func_088BC44C(s32, s32);

s32 func_088BC524(s32 arg0) {
    s32 temp_s1;
    s32 temp_s2;

    if ((arg0 != 0) && ((temp_s2 = func_088BC3FC(), temp_s1 = func_088BC424(), (func_088BC44C(temp_s2, arg0) != 0)) || (func_088BC44C(temp_s1, arg0) != 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
