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
int Field_GetScript(void);

s32 FieldScreen_IsFadeDone(void)
{
    s32 temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    temp_v0 = Field_GetScript();
    if (temp_v0 != 0) {
        temp_a0_2 = M2C_FIELD(M2C_FIELD(temp_v0, void **, 0xD4), void **, 0x88);
        if (M2C_FIELD(temp_a0_2, s32 *, 0x8C50) & 1) {
            temp_a0 = ((void *)((s8 *)temp_a0_2 + 0x8AC0));
            return M2C_FIELD(temp_a0, s32 *, 0x194) == (M2C_FIELD(temp_a0, s32 *, 0x198) << 8);
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
