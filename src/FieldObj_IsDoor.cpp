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

#ifdef __cplusplus
extern "C" {
#endif
s32 strlen(s32);
s32 strncmp(s32, s32, s32);
extern s32 D_08A29650;
extern s32 D_08A29654;

s32 FieldObj_IsDoor(s32 arg0)
{
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A29650, temp_s0 = arg0 + 0x120, (strncmp(temp_s0, temp_s1, strlen(temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29654, (strncmp(temp_s0, temp_s1_2, strlen(temp_s1_2)) == 0)))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
