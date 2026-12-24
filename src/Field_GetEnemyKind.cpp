#include "game/field_scene.h"
#include "game/field_funcs.h"

int Field_GetEnemyKind(void)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        ret = r0->enemyKind;
    } else {
        ret = -1;
    }
    return ret;
}
