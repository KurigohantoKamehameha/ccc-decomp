typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK D_089AC944;

s32 LookAtNpc_FindInTable2(s32 arg0, s32 *arg1, s32 *arg2)
{
    M2C_UNK *var_a3;
    u32 var_t0;

    var_t0 = 0;
    var_a3 = &D_089AC944;
loop_1:
    var_t0 += 1;
    if (arg0 != M2C_FIELD(var_a3, s32 *, 0xC)) {
        var_a3 += 4;
        if (var_t0 >= 6U) {
            return 0;
        }
        goto loop_1;
    }
    *arg1 = M2C_FIELD(var_a3, s32 *, 0);
    *arg2 = M2C_FIELD(var_a3, s32 *, 4);
    return 1;
}

#ifdef __cplusplus
}
#endif
