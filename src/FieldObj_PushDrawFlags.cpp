typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_FieldObjLists;

void FieldObj_PushDrawFlags(s32 arg0) {
    s32 *var_a2;
    u32 temp_t1;
    s32 var_a3;
    void *temp_t0;
    void *temp_t0_2;
    void *var_a1;

    var_a3 = 0;
    var_a2 = &g_FieldObjLists;
    do {
        temp_t0 = *var_a2 + 0x230;
        var_a1 = M2C_FIELD(temp_t0, void **, 4);
        if (var_a1 != temp_t0) {
            do {
                temp_t0_2 = M2C_FIELD(var_a1, void **, 0);
                temp_t1 = M2C_FIELD(temp_t0_2, s32 *, 0xF0);
                M2C_FIELD(temp_t0_2, s32 *, 0x1D8) = temp_t1;
                M2C_FIELD(temp_t0_2, s32 *, 0xF0) = (s32) (temp_t1 | (u32) arg0);
                var_a1 = M2C_FIELD(var_a1, void **, 4);
            } while (var_a1 != (*var_a2 + 0x230));
        }
        var_a3 += 1;
        var_a2 += 1;
    } while (var_a3 < 4);
}

#ifdef __cplusplus
}
#endif
