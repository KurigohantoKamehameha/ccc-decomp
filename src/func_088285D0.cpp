typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088282AC(s32, s32, s32, s32);
M2C_UNK func_088284FC(s32, s32, s32, s32);

void func_088285D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a2;
    s32 temp_a3;

    temp_a3 = arg2 & 0xFF;
    temp_a2 = arg3 & 0xFF;
    if (arg1 < 0xA) {
        func_088282AC(arg0, arg1, temp_a3, temp_a2);
        return;
    }
    func_088284FC(arg0, temp_a3, temp_a2, temp_a3);
}

#ifdef __cplusplus
}
#endif
