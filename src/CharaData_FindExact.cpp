#define NULL 0
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK g_CharaDataList;

void *CharaData_FindExact(s32 arg0, s32 arg1, s32 arg2)
{
    void *temp_v0;
    void *var_a3;

    var_a3 = M2C_FIELD(&g_CharaDataList, void **, 4);
    if (var_a3 != &g_CharaDataList) {
loop_1:
        temp_v0 = M2C_FIELD(var_a3, void **, 0);
        if ((M2C_FIELD(temp_v0, s32 *, 0) != arg0) || (M2C_FIELD(temp_v0, s32 *, 0xC) != arg2) || (M2C_FIELD(temp_v0, s32 *, 0x10) != arg1)) {
            var_a3 = M2C_FIELD(var_a3, void **, 4);
            if (var_a3 == &g_CharaDataList) {

                return NULL;
            }
            goto loop_1;
        }
        return temp_v0;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
