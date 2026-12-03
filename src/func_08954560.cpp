typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_08947A50(s32);
M2C_UNK func_0895569C(s16);
M2C_UNK func_08999D20(void *, M2C_UNK, M2C_UNK);

void func_08954560(void *arg0) {
    s32 temp_a0;
    s32 var_s2;
    void *var_s1;

    var_s2 = 0;
    var_s1 = arg0;
    do {
        func_0895569C(M2C_FIELD(var_s1, s16 *, 0x92));
        var_s2 += 1;
        var_s1 = (void *)((s8 *)var_s1 + 2);
    } while (var_s2 < 0x20);
    func_08999D20(((void *)((s8 *)arg0 + 0x92)), -1, 0x40);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0xD8);
    M2C_FIELD(arg0, s8 *, 0xD2) = 0;
    if (temp_a0 != 0) {
        func_08947A50(temp_a0);
        M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    }
}

#ifdef __cplusplus
}
#endif
