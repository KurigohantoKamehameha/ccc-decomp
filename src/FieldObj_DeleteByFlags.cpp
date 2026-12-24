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

void FieldObj_DeleteByFlags(s32 arg0)
{
    s32 *var_s2;
    s32 var_s3;
    void *temp_a0;
    void *temp_a0_2;
    void *var_s1;

    var_s3 = 0;
    var_s2 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s2 + 0x230;
        var_s1 = M2C_FIELD(temp_a0, void **, 4);
        if (var_s1 != temp_a0) {
            do {
                temp_a0_2 = M2C_FIELD(var_s1, void **, 0);
                var_s1 = M2C_FIELD(var_s1, void **, 4);
                if (M2C_FIELD(temp_a0_2, s32 *, 0xEC) & arg0) {
                    FieldObj_Delete(temp_a0_2);
                }
            } while (var_s1 != (*var_s2 + 0x230));
        }
        var_s3 += 1;
        var_s2 += 1;
    } while (var_s3 < 4);
}

#ifdef __cplusplus
}
#endif
