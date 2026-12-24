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
s32 strcmp(s32, M2C_UNK *);
s32 strlen(s32);
s32 strncmp(s32, s32, s32);
extern M2C_UNK D_089BDAC4;
extern M2C_UNK D_089BDAD0;
extern s32 D_08A2965C;
extern s32 D_08A29660;
extern s32 D_08A29664;

s32 FieldObj_IsWall(s32 arg0)
{
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A2965C, temp_s0 = arg0 + 0x120, (strncmp(temp_s0, temp_s1, strlen(temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29660, (strncmp(temp_s0, temp_s1_2, strlen(temp_s1_2)) == 0)) ||
            (temp_s1_3 = D_08A29664, (strncmp(temp_s0, temp_s1_3, strlen(temp_s1_3)) == 0)) ||
            (strcmp(temp_s0, &D_089BDAC4) == 0) || (strcmp(temp_s0, &D_089BDAD0) == 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
