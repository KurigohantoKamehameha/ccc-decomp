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
void EffectScreen_SetWorkBuffer(int);
extern M2C_UNK g_EffectSystem;

void EffectSystem_SetWorkBuffer(s32 arg0)
{
    if (M2C_FIELD(&g_EffectSystem, s32 *, 0) & 1) {
        M2C_FIELD(&g_EffectSystem, s32 *, 4) = arg0;
        EffectScreen_SetWorkBuffer(arg0);
    }
}

#ifdef __cplusplus
}
#endif
