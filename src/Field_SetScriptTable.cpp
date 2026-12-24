#include "game/field_scene.h"

extern "C" FieldScene *Field_Get();

extern "C" void Field_SetScriptTable(int p0)
{
    FieldScene *r0 = Field_Get();
    if (r0 != 0) {
        r0->scriptTable = p0;
        return;
    }
    return;
}
