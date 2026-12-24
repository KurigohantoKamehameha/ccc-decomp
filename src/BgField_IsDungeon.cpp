#include "game/bg_field.h"

extern "C" void Area_IsDungeon(void *);

extern "C" void BgField_IsDungeon(BgField *s)
{
    Area_IsDungeon(((void *)s->id));
}
