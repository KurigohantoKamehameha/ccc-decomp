typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088CB8CC(s32);
M2C_UNK func_088CBAF4(s32);
s32 Mem_New(M2C_UNK);
extern s32 D_08A29524;

void func_088CB790(void) {
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0;
    temp_v0 = Mem_New(0xC0);
    if (temp_v0 != 0) {
        func_088CB8CC(temp_v0);
        var_s1 = temp_v0;
    }
    D_08A29524 = var_s1;
    func_088CBAF4(var_s1);
}

#ifdef __cplusplus
}
#endif
