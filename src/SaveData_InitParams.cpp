typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK SaveData_SetSystemParams(s32, void *);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK);
M2C_UNK strcpy(void *, M2C_UNK *);
extern M2C_UNK D_08A1C838;
extern M2C_UNK D_08A1C858;
extern M2C_UNK D_08A1D03C;
extern M2C_UNK D_08A1D084;
extern M2C_UNK D_08A1D090;
extern M2C_UNK *D_08A29A50;
extern s32 D_08A29B10;
extern M2C_UNK D_67418;

void SaveData_InitParams(s32 *arg0, void *arg1) {
    memset(arg1, 0, 0x600);
    SaveData_SetSystemParams(D_08A29B10, arg1);
    M2C_FIELD(arg1, s32 *, 0) = 0x600;
    M2C_FIELD(arg1, s32 *, 0x38) = 1;
    strcpy(((void *)((s8 *)arg1 + 0x3C)), &D_08A1D084);
    strcpy(((void *)((s8 *)arg1 + 0x4C)), &D_08A1D03C);
    M2C_FIELD(arg1, M2C_UNK **, 0x60) = &D_08A1C858;
    strcpy(((void *)((s8 *)arg1 + 0x64)), &D_08A1D090);
    M2C_FIELD(arg1, s32 *, 0x74) = (s32) *arg0;
    M2C_FIELD(arg1, M2C_UNK **, 0x78) = &D_67418;
    M2C_FIELD(arg1, M2C_UNK **, 0x7C) = &D_67418;
    strcpy(((void *)((s8 *)arg1 + 0x80)), D_08A29A50);
    M2C_FIELD(arg1, s8 *, 0x580) = 8;
    memcpy(((void *)((s8 *)arg1 + 0x5DC)), &D_08A1C838, 0x10);
    M2C_FIELD(arg1, s32 *, 0x5EC) = 0;
    M2C_FIELD(arg1, s32 *, 0x5C8) = 3;
}

#ifdef __cplusplus
}
#endif
