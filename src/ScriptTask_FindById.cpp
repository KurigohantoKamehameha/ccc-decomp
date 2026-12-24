#define NULL 0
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
extern M2C_UNK g_ScriptTaskList;

void *ScriptTask_FindById(s32 arg0)
{
    void *temp_v0;
    void *var_a1;

    var_a1 = M2C_FIELD(&g_ScriptTaskList, void **, 4);
    if (arg0 == -1) {
        if (var_a1 != NULL) {
            return M2C_FIELD(var_a1, void **, 8);
        }

        return NULL;
    }
    if (var_a1 != NULL) {
    loop_4:
        temp_v0 = M2C_FIELD(var_a1, void **, 8);
        var_a1 = M2C_FIELD(var_a1, void **, 4);
        if (M2C_FIELD(temp_v0, s32 *, 0x48) != arg0) {
            if (var_a1 == NULL) {
                return NULL;
            }
            goto loop_4;
        }
        return temp_v0;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
