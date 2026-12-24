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
s32 FieldObj_IsTreasure();
s32 FieldObj_IsRareTreasure(s32);
s32 FieldObj_IsTrap(s32);
s32 FieldObj_IsStairs(s32);
s32 FieldObj_IsCheckpoint(s32);
s32 FieldObj_IsDoor(s32);
s32 FieldObj_IsRecovery(s32);
s32 FieldObj_IsSwitch(s32);
s32 FieldObj_IsEnemyFlagObj(s32);
s32 FieldObj_IsWall(s32);

s32 FieldObj_IsMinimapIcon(s32 arg0)
{
    if ((FieldObj_IsTreasure() != 0) || (FieldObj_IsRareTreasure(arg0) != 0) || (FieldObj_IsTrap(arg0) != 0) ||
        (FieldObj_IsStairs(arg0) != 0) || (FieldObj_IsCheckpoint(arg0) != 0) || (FieldObj_IsDoor(arg0) != 0) ||
        (FieldObj_IsRecovery(arg0) != 0) || (FieldObj_IsSwitch(arg0) != 0) || (FieldObj_IsEnemyFlagObj(arg0) != 0) ||
        (FieldObj_IsWall(arg0) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
