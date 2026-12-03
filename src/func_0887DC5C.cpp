typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Flag_Set(int, int);
int Flag_Get(int);
M2C_UNK memset(s8 *, M2C_UNK, M2C_UNK);

void func_0887DC5C(u8 *arg0) {
    s32 var_a0;
    s32 var_s2;
    u8 *var_a1;
    u8 *var_s1;

    var_s2 = 0;
    var_s1 = arg0;
    do {
        if (Flag_Get(M2C_FIELD(var_s1, s32 *, 0)) != 0) {
            Flag_Set(M2C_FIELD(var_s1, s32 *, 0x18), 1);
        }
        var_s2 += 1;
        var_s1 = (s8 *)((s8 *)var_s1 + 4);
    } while (var_s2 < 5);
    if (M2C_FIELD(arg0, u8 *, 0x221) != 0) {
        Flag_Set(M2C_FIELD(arg0, s32 *, 0x48), 1);
    }
    M2C_FIELD(arg0, s32 *, 0x48) = -1;
    memset(((s8 *)((s8 *)arg0 + 0x90)), -1, 0x180);
    M2C_FIELD(arg0, s32 *, 0x210) = 0;
    var_a0 = 0;
    var_a1 = arg0;
    do {
        var_a1 = arg0 + var_a0;
        var_a0 += 1;
        M2C_FIELD(var_a1, s8 *, 0x21C) = 0;
    } while (var_a0 < 6);
}

#ifdef __cplusplus
}
#endif
