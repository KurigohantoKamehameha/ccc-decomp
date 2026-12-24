typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK g_NameEntryScrollBarPos;

void NameEntry_StaticInit(void) {
    M2C_FIELD(&g_NameEntryScrollBarPos, f32 *, 0) = 471.0f;
    M2C_FIELD(&g_NameEntryScrollBarPos, f32 *, 4) = 124.0f;
}

#ifdef __cplusplus
}
#endif
