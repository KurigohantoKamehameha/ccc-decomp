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
void FieldObj_Delete(void *);
extern s32 g_FieldObjLists;

void FieldObj_DeleteAll(void)
{
    s32 *var_s0;
    s32 var_s1;
    void *temp_a1;
    void *temp_s2;
    void *var_a0;

    var_s1 = 0;
    var_s0 = &g_FieldObjLists;
    do {
        temp_a1 = *var_s0 + 0x230;
        var_a0 = M2C_FIELD(temp_a1, void **, 4);
        if (var_a0 != temp_a1) {
            do {
                temp_s2 = M2C_FIELD(var_a0, void **, 4);
                FieldObj_Delete(M2C_FIELD(var_a0, void **, 0));
                var_a0 = temp_s2;
            } while (var_a0 != (*var_s0 + 0x230));
        }
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 4);
}

#ifdef __cplusplus
}
#endif
