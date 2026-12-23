typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 strcmp(s32, s32);
extern s32 g_FieldObjLists;

void FieldObj_ClearFlagsByName(s32 arg0, s32 arg1) {
    s32 *var_s4;
    s32 var_s5;
    void *temp_a0;
    void *temp_s2;
    void *var_s3;

    var_s5 = 0;
    var_s4 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s4 + 0x230;
        var_s3 = M2C_FIELD(temp_a0, void **, 4);
        if (var_s3 != temp_a0) {
            do {
                temp_s2 = M2C_FIELD(var_s3, void **, 0);
                if (strcmp((s32) ((s8 *) temp_s2 + 0x120), arg0) == 0) {
                    M2C_FIELD(temp_s2, s32 *, 0xEC) = (s32) (M2C_FIELD(temp_s2, s32 *, 0xEC) & ~arg1);
                }
                var_s3 = M2C_FIELD(var_s3, void **, 4);
            } while (var_s3 != (*var_s4 + 0x230));
        }
        var_s5 += 1;
        var_s4 += 1;
    } while (var_s5 < 4);
}

#ifdef __cplusplus
}
#endif
