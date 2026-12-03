typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_08955F54(M2C_UNK);
M2C_UNK func_08956A28();
M2C_UNK func_08956B50();
extern s32 D_08AF0CE0;

void func_089568F8(void) {
    func_08956A28();
    if (D_08AF0CE0 & 8) {
        func_08955F54(1);
    } else {
        func_08955F54(0);
    }
    func_08956B50();
}

#ifdef __cplusplus
}
#endif
