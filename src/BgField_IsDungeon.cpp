#include "game/bg_field.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"

void BgField_IsDungeon(BgField *bgField)
{
    Area_IsDungeon((int)((void *)bgField->id));
}
