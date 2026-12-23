typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 TexRef_GetClutSize(void *arg0) {
    u16 temp_a0;
    u16 temp_a1;
    void *temp_a0_2;

    if (M2C_FIELD(arg0, s32 *, 0) & 4) {
        temp_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0xC);
        temp_a1 = M2C_FIELD(temp_a0_2, u16 *, 0);
        temp_a0 = M2C_FIELD(temp_a0_2, u16 *, 2);
        if ((s32) temp_a1 < 2) {
            if ((s32) temp_a1 >= 0) {
                return temp_a0 * 2;
            }

            return 0;
        }
        if ((s32) temp_a1 >= 3) {
            if ((s32) temp_a1 < 4) {
                return temp_a0 * 4;
            }

            return 0;
        }
        return temp_a0 * 2;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
