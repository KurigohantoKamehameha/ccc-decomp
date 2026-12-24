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

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK GameOverState_vtable;

M2C_UNK **GameOverState_Ctor(M2C_UNK **arg0)
{
    *arg0 = &GameOverState_vtable;
    return arg0;
}

#ifdef __cplusplus
}
#endif
