typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 Heap_Get(M2C_UNK);
M2C_UNK func_0890E5BC(s32, M2C_UNK);
M2C_UNK Heap_Free(s32, s32);

void func_089A50C8(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        func_0890E5BC(arg0, 0);
        if (arg1 & 1) {
            Heap_Free(Heap_Get(3), arg0);
        }
    }
}

#ifdef __cplusplus
}
#endif
