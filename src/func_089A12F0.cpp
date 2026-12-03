typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
void * func_088B9400(void *);
s32 func_089A12F0(s32 arg0) {
    func_088B9400((void *) arg0);
    func_088B9400(arg0 + 0x50);
    func_088B9400(arg0 + 0xA0);
    func_088B9400(arg0 + 0xF0);
    return arg0;
}

#ifdef __cplusplus
}
#endif
