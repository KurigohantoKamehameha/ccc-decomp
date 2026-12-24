#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

struct BE {
    int v;
    char pad[0x6BC];
};

void BgField_SetModelFlags(BgField *bgField, int i, int v)
{
    if (((struct BE *)bgField->models))
        ((struct BE *)bgField->models)[i].v = v;
}
