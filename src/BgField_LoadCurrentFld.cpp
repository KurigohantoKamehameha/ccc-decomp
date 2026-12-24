#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

void BgField_LoadCurrentFld(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    Field_LoadFld((BgField *)r0, (Actor *)p0, p1);
    return;
}
