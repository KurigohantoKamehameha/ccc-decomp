#include "game/bg_field.h"

extern "C" void Area_IsDungeon(void *);

extern "C" void BgField_IsDungeon(BgField *bgField)
{
    Area_IsDungeon(((void *)bgField->id));
}
