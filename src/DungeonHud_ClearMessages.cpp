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

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int PopupDialog_Close(void *);

void DungeonHud_ClearMessages(void *arg0)
{
    M2C_FIELD(arg0, s32 *, 0x2694) = 0;
    M2C_FIELD(arg0, s32 *, 0x2698) = 0;
    M2C_FIELD(arg0, s32 *, 0x26A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x269C) = 0;
    M2C_FIELD(arg0, s32 *, 0x26A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x26AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x2690) = -1;
    PopupDialog_Close(((void *)((s8 *)arg0 + 0x14C0)));
}

#ifdef __cplusplus
}
#endif
