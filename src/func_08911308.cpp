typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 func_089115C0();
M2C_UNK func_0899B8AC(s32, M2C_UNK);
M2C_UNK func_0899B9CC(s32, M2C_UNK);
extern s32 D_08A29A98;

void func_08911308(M2C_UNK arg0, M2C_UNK arg1) {
    s32 temp_s1;
    s32 temp_v0;

    temp_v0 = func_089115C0();
    if (temp_v0 != -1) {
        temp_s1 = temp_v0 * 0x2C;
        func_0899B8AC(M2C_FIELD((D_08A29A98 + temp_s1), s32 *, 0x18), arg1);
        func_0899B9CC(M2C_FIELD((D_08A29A98 + temp_s1), s32 *, 0x18), arg1);
    }
}

#ifdef __cplusplus
}
#endif
