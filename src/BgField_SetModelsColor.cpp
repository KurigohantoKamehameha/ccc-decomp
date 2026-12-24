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
void BgField_SetModelsColor(void *arg0, s32 arg1)
{
    s32 var_a3;
    s32 var_t0;
    void *temp_a2;

    var_t0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        var_a3 = 0;
        do {
            temp_a2 = (void *)(M2C_FIELD(arg0, s32 *, 8) + var_a3);
            if (M2C_FIELD(temp_a2, s32 *, 0) & 1) {
                M2C_FIELD(temp_a2, s32 *, 0x1F0) = arg1;
                M2C_FIELD(temp_a2, s32 *, 0x10) = (s32)(M2C_FIELD(temp_a2, s32 *, 0x10) | 0x80);
            }
            var_t0 += 1;
            var_a3 += 0x6C0;
        } while (var_t0 < 5);
    }
}

#ifdef __cplusplus
}
#endif
