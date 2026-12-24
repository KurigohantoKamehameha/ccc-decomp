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
s32 atoi(s32);
s32 FieldObj_IsEnemyFlagObj();
s32 strlen(M2C_UNK *);
extern M2C_UNK D_089BDB7C;

s32 FieldObj_IsEnemyFlag(s32 arg0)
{
    if (FieldObj_IsEnemyFlagObj() == 0) {
        return -1;
    }
    return atoi(arg0 + strlen(&D_089BDB7C) + 0x140);
}

#ifdef __cplusplus
}
#endif
