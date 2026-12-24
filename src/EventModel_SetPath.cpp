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
M2C_UNK memcpy(s32, M2C_UNK, s32);
s32 strlen(M2C_UNK);

void EventModel_SetPath(void *arg0, M2C_UNK arg1)
{
    memcpy((s32)(void *)((s8 *)arg0 + 0x6C), arg1, strlen(arg1));
    M2C_FIELD(arg0, s32 *, 0x4C) = 1;
}

#ifdef __cplusplus
}
#endif
