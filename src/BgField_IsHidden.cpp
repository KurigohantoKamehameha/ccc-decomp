#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

int BgField_IsHidden(BgField *bgField)
{
    return ((bgField->flags & 0x2) != 0);
}
