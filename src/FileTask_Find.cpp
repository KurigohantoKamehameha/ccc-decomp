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
s32 strcmp(void *, s32);
extern M2C_UNK g_FileTaskList;

void *FileTask_Find(s32 arg0)
{
    s32 temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s4 = M2C_FIELD(&g_FileTaskList, void **, 4);
    if (var_s4 != &g_FileTaskList) {
    loop_2:
        temp_s3 = M2C_FIELD(var_s4, void **, 0);
        temp_a0 = M2C_FIELD(temp_s3, s32 *, 0x44);
        if ((temp_a0 == 0x32) || (temp_a0 == 0x33) || (strcmp(temp_s3, arg0) != 0)) {
            var_s4 = M2C_FIELD(var_s4, void **, 4);
            if (var_s4 == &g_FileTaskList) {
                return NULL;
            }
            goto loop_2;
        }
        return temp_s3;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
