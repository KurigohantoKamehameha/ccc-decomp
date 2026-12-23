typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void LookTurn_Return(void *arg0) {
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;

    temp_f13 = M2C_FIELD(arg0, f32 *, 4);
    if (temp_f13 < 0.0f) {
        temp_f13_2 = temp_f13 + 5.0f;
        M2C_FIELD(arg0, f32 *, 4) = temp_f13_2;
        if (!(temp_f13_2 <= 0.0f)) {
            M2C_FIELD(arg0, f32 *, 4) = 0.0f;
        }
    } else if (!(temp_f13 <= 0.0f)) {
        temp_f13_3 = temp_f13 - 5.0f;
        M2C_FIELD(arg0, f32 *, 4) = temp_f13_3;
        if (temp_f13_3 < 0.0f) {
            M2C_FIELD(arg0, f32 *, 4) = 0.0f;
        }
    }
}

#ifdef __cplusplus
}
#endif
