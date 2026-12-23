typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
int func_088939A8(void);
int func_08893A0C(void *);
extern s32 D_08A2B630;
extern s32 D_08A2B634;
extern s32 D_08A2B638;

void Field_HideObjective(void) {
    D_08A2B634 = 0;
    D_08A2B638 = 0;
    D_08A2B630 = 0;
    func_08893A0C(func_088939A8());
}

#ifdef __cplusplus
}
#endif
