typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
int func_08908D18(int);
M2C_UNK func_0890A520(s32, s32, s32, s32);

void func_08909DAC(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_s3;

    temp_v0 = func_08908D18(arg0);
    var_s3 = 0;
    if (var_s3 < temp_v0) {
        do {
            func_0890A520(arg0, arg1, arg2, var_s3);
            var_s3 += 1;
        } while (var_s3 < temp_v0);
    }
}

#ifdef __cplusplus
}
#endif
