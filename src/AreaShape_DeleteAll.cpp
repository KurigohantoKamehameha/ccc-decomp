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

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK AreaShape_Delete(s32);
extern M2C_UNK g_AreaShapeList;

void AreaShape_DeleteAll(void)
{
    void *temp_s1;
    void *var_a0;

    var_a0 = M2C_FIELD(&g_AreaShapeList, void **, 4);
    if (var_a0 != &g_AreaShapeList) {
        do {
            temp_s1 = M2C_FIELD(var_a0, void **, 4);
            AreaShape_Delete(M2C_FIELD(var_a0, s32 *, 0));
            var_a0 = temp_s1;
        } while (var_a0 != &g_AreaShapeList);
    }
}

#ifdef __cplusplus
}
#endif
