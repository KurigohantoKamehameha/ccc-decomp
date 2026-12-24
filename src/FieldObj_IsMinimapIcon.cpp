#include "game/field_obj_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int FieldObj_IsMinimapIcon(FieldObj *fieldObj)
{
    if ((FieldObj_IsTreasure((int)fieldObj) != 0) || (FieldObj_IsRareTreasure((int)fieldObj) != 0) || (FieldObj_IsTrap(fieldObj) != 0) ||
        (FieldObj_IsStairs((int)fieldObj) != 0) || (FieldObj_IsCheckpoint((int)fieldObj) != 0) || (FieldObj_IsDoor((int)fieldObj) != 0) ||
        (FieldObj_IsRecovery((int)fieldObj) != 0) || (FieldObj_IsSwitch((int)fieldObj) != 0) || (FieldObj_IsEnemyFlagObj(fieldObj) != 0) ||
        (FieldObj_IsWall((int)fieldObj) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
