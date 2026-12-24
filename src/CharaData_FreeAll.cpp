typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK CharaData_Free(void *);
extern M2C_UNK g_CharaDataList;

void CharaData_FreeAll(void) {
    void **temp_s1;
    void **var_a0;
    void *temp_a0;

    var_a0 = M2C_FIELD(&g_CharaDataList, void ***, 4);
    if (var_a0 != &g_CharaDataList) {
        do {
            temp_a0 = *var_a0;
            temp_s1 = M2C_FIELD(temp_a0, void ***, 0x27C);
            CharaData_Free(temp_a0);
            var_a0 = temp_s1;
        } while (var_a0 != &g_CharaDataList);
    }
}

#ifdef __cplusplus
}
#endif
