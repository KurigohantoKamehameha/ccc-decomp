typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 NameEntry_PrevStateRefEquals(void *arg0, void *arg1)
{
    s32 var_a2;

    var_a2 = 0;
    if ((M2C_FIELD(arg0, s16 *, 0xA) == M2C_FIELD(arg1, s16 *, 2)) &&
        (M2C_FIELD(arg0, s16 *, 8) == M2C_FIELD(arg1, s16 *, 0)) &&
        (M2C_FIELD(arg0, s32 *, 0xC) == M2C_FIELD(arg1, s32 *, 4))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}

#ifdef __cplusplus
}
#endif
