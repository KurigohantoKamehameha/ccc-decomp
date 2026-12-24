#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

void BgField_SetTrapEnterSub(BgField *bgField, int x)
{
    bgField->trapEnterSub = x;
}
