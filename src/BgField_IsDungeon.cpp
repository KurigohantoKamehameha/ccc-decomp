#include "game/bg_field.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"

int BgField_IsDungeon(BgField *bgField)
{
    return Area_IsDungeon((int)((void *)bgField->id));
}
