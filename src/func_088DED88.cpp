typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 FieldObj_IsTreasure();
s32 FieldObj_IsRareTreasure(s32);
s32 func_088DE9F0(s32);
s32 FieldObj_IsStairs(s32);
s32 FieldObj_IsCheckpoint(s32);
s32 func_088DEAE8(s32);
s32 FieldObj_IsRecovery(s32);
s32 FieldObj_IsSwitch(s32);
s32 func_088DEC34(s32);
s32 FieldObj_IsWall(s32);

s32 func_088DED88(s32 arg0) {
    if ((FieldObj_IsTreasure() != 0) || (FieldObj_IsRareTreasure(arg0) != 0) || (func_088DE9F0(arg0) != 0) || (FieldObj_IsStairs(arg0) != 0) || (FieldObj_IsCheckpoint(arg0) != 0) || (func_088DEAE8(arg0) != 0) || (FieldObj_IsRecovery(arg0) != 0) || (FieldObj_IsSwitch(arg0) != 0) || (func_088DEC34(arg0) != 0) || (FieldObj_IsWall(arg0) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
