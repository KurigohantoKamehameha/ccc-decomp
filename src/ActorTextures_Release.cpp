typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void TexBank_Destroy(void *);
void ActorTextures_Release(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        TexBank_Destroy(arg0);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = -1;
    M2C_FIELD(arg0, s32 *, 0x14) = -1;
    M2C_FIELD(arg0, s32 *, 0x10) = -1;
}

#ifdef __cplusplus
}
#endif
