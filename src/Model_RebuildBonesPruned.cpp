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
s32 Model_GetBoneById(void *, M2C_UNK);
s32 Model_FindBoneByName(void *, s32);
M2C_UNK Model_RebuildBoneTreePruned(void *, M2C_UNK, M2C_UNK, M2C_UNK);

void Model_RebuildBonesPruned(void *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3)
{
    s32 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        temp_v0 = Model_GetBoneById(arg0, arg1);
        if ((temp_v0 != 0) && (Model_FindBoneByName(arg0, temp_v0) >= 0)) {
            Model_RebuildBoneTreePruned(arg0, arg1, arg2, arg3);
        }
    }
}

#ifdef __cplusplus
}
#endif
