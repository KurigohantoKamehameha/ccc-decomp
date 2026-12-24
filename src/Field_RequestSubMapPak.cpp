#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

void Field_RequestSubMapPak(int p0, int p1, int p2)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_RequestSubMapPak((FieldMapPack *)r0, p0, p1, p2);
    return;
}
