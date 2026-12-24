#ifdef __cplusplus
extern "C" {
#endif
int FieldObj_IsTreasure();
int FieldObj_IsRareTreasure(int);
int FieldObj_IsTrap(int);
int FieldObj_IsStairs(int);
int FieldObj_IsCheckpoint(int);
int FieldObj_IsDoor(int);
int FieldObj_IsRecovery(int);
int FieldObj_IsSwitch(int);
int FieldObj_IsEnemyFlagObj(int);
int FieldObj_IsWall(int);

int FieldObj_IsMinimapIcon(int arg0)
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
