typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_FieldObjLists;

void FieldObj_PopDrawFlags(void) {
    s32 *var_a1;
    s32 var_a2;
    void *temp_a3;
    void *temp_a3_2;
    void *var_a0;

    var_a2 = 0;
    var_a1 = &g_FieldObjLists;
    do {
        temp_a3 = *var_a1 + 0x230;
        var_a0 = M2C_FIELD(temp_a3, void **, 4);
        if (var_a0 != temp_a3) {
            do {
                temp_a3_2 = M2C_FIELD(var_a0, void **, 0);
                M2C_FIELD(temp_a3_2, s32 *, 0xF0) = (s32) M2C_FIELD(temp_a3_2, s32 *, 0x1D8);
                var_a0 = M2C_FIELD(var_a0, void **, 4);
            } while (var_a0 != (*var_a1 + 0x230));
        }
        var_a2 += 1;
        var_a1 += 1;
    } while (var_a2 < 4);
}

#ifdef __cplusplus
}
#endif
