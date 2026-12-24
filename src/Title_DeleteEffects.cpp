typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Effect_Delete(s32);

void Title_DeleteEffects(void *arg0)
{
    s32 temp_a0;
    s32 var_s2;
    void *var_s1;

    var_s2 = 5;
    var_s1 = ((void *)((s8 *)arg0 + 0x14));
    do {
        Effect_Delete(M2C_FIELD(var_s1, s32 *, 0x74));
        M2C_FIELD(var_s1, s32 *, 0x74) = 0;
        var_s2 -= 1;
        var_s1 = (void *)((s8 *)var_s1 - 4);
    } while (var_s2 >= 0);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x8C);
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    if (temp_a0 != 0) {
        Effect_Delete(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    }
}

#ifdef __cplusplus
}
#endif
