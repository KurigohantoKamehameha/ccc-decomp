#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

void BgField_SetTrapLeaveSub(BgField *bgField, int x)
{
    bgField->trapLeaveSub = x;
}
