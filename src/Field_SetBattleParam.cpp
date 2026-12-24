#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

void Field_SetBattleParam(BattleParam *battleParam, int b, int c, int d)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_SetBattleParam((FieldScene *)p, battleParam);
}
