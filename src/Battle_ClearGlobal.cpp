typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
void func_0883FAF4(void);
extern s32 g_Battle;

void Battle_ClearGlobal(void) {
    g_Battle = 0;
    func_0883FAF4();
}

#ifdef __cplusplus
}
#endif
