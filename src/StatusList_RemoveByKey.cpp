typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int StatusList_Remove(int);
extern s32 g_StatusPool;
extern M2C_UNK g_StatusList;

void StatusList_RemoveByKey(s32 arg0) {
    s32 *temp_a0;
    void *var_s1;

    if (g_StatusPool != 0) {
        var_s1 = M2C_FIELD(&g_StatusList, void **, 4);
        if (var_s1 != &g_StatusList) {
            do {
                temp_a0 = M2C_FIELD(var_s1, s32 **, 0);
                var_s1 = M2C_FIELD(var_s1, void **, 4);
                if (*temp_a0 == arg0) {
                    StatusList_Remove((s32) temp_a0);
                }
            } while (var_s1 != &g_StatusList);
        }
    }
}

#ifdef __cplusplus
}
#endif
