typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int BgField_Get(void);
void Field_ReleaseResidentPak(void);
void func_08966394(void);
int Field_Get(void);
s32 func_0896B124(s32);
s32 func_0896B24C(s32);

void func_089662E4(void) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = M2C_FIELD(Field_Get(), s32 *, 0x50);
    temp_s0 = BgField_Get();
    if ((func_0896B124(temp_s1) != 0) || (func_0896B24C(temp_s1) != 0)) {
        if ((temp_s0 != 0) && (M2C_FIELD(temp_s0, s32 *, 0x1AC) != 1)) {
            func_08966394();
            Field_ReleaseResidentPak();
        }
    } else if ((temp_s0 != 0) && (M2C_FIELD(temp_s0, s32 *, 0x1AC) == 1)) {
        func_08966394();
        Field_ReleaseResidentPak();
    }
}

#ifdef __cplusplus
}
#endif
