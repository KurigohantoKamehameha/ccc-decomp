struct FieldObj;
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

int FieldObj_IsMinimapIcon(FieldObj *fieldObj)
{
    if ((FieldObj_IsTreasure() != 0) || (FieldObj_IsRareTreasure((int)fieldObj) != 0) || (FieldObj_IsTrap((int)fieldObj) != 0) ||
        (FieldObj_IsStairs((int)fieldObj) != 0) || (FieldObj_IsCheckpoint((int)fieldObj) != 0) || (FieldObj_IsDoor((int)fieldObj) != 0) ||
        (FieldObj_IsRecovery((int)fieldObj) != 0) || (FieldObj_IsSwitch((int)fieldObj) != 0) || (FieldObj_IsEnemyFlagObj((int)fieldObj) != 0) ||
        (FieldObj_IsWall((int)fieldObj) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
