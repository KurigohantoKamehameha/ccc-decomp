#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

void Field_Unload(void)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    FieldScene_Unload((FieldScene *)r0);
    BgField_ReleaseMapPak();
    return;
}
