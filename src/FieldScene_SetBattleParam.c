#include "game/field_scene.h"

void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param)
{
    scene->battle = *param;
}
