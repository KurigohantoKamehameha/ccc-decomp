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
void PaletteAnim_Update(void *);
void Model_Update(void *);

void BgField_UpdateModels(void *arg0)
{
    s32 *temp_a1;
    s32 temp_a0;
    s32 var_s1;
    s32 var_s2;

    var_s2 = 0;
    var_s1 = 0;
    do {
        temp_a1 = (s32 *)(M2C_FIELD(arg0, s32 *, 8) + var_s1);
        temp_a0 = *temp_a1;
        if ((temp_a0 & 1) && !(temp_a0 & 0x20)) {
            PaletteAnim_Update(((s32 *)((s8 *)temp_a1 + 0x280)));
            Model_Update((void *)(M2C_FIELD(arg0, s32 *, 8) + var_s1 + 0x10));
        }
        var_s2 += 1;
        var_s1 += 0x6C0;
    } while (var_s2 < 5);
}

#ifdef __cplusplus
}
#endif
