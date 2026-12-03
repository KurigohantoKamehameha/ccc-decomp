typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void func_0880B4AC(void *, int, int);
void func_0880B4F8(void *, int, int, int);
int Actor_FindByName(int);
extern M2C_UNK D_089A7B34;
extern M2C_UNK D_08AF5E18;

void func_08807580(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;

    temp_v0 = Actor_FindByName((s32) &D_089A7B34);
    if (temp_v0 != 0) {
        temp_a1 = M2C_FIELD(temp_v0, s32 *, 0x14);
        switch (temp_a1) {
        case 0:
            func_0880B4AC((void *) temp_v0, arg0, arg1);
            break;
        case 1:
            func_0880B4F8((void *) temp_v0, arg0, arg1, arg2);
            break;
        }
    }
    M2C_FIELD(&D_08AF5E18, s32 *, 0x10) = arg0;
    M2C_FIELD(&D_08AF5E18, s32 *, 0x14) = arg1;
    M2C_FIELD(&D_08AF5E18, s32 *, 0x18) = arg2;
}

#ifdef __cplusplus
}
#endif
