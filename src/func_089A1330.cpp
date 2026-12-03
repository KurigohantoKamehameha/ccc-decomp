typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088B94F8(s32, M2C_UNK);
M2C_UNK Mem_Free(s32);

void func_089A1330(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        func_088B94F8(arg0 + 0xF0, 2);
        func_088B94F8(arg0 + 0xA0, 2);
        func_088B94F8(arg0 + 0x50, 2);
        func_088B94F8(arg0, 2);
        if (arg1 & 1) {
            Mem_Free(arg0);
        }
    }
}

#ifdef __cplusplus
}
#endif
