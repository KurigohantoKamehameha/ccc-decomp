#include "game/field_scene.h"

extern "C" FieldScene *Field_Get();

extern "C" void Field_SetPointTable(int p0)
{
    FieldScene *r0 = Field_Get();
    if (r0 != 0) {
        r0->pointTable = p0;
        return;
    }
    return;
}
