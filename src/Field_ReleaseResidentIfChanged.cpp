#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Field_ReleaseResidentIfChanged(void)
{
    int temp_s0;
    int temp_s1;

    temp_s1 = (*(int *)((char *)(Field_Get()) + 0x50));
    temp_s0 = BgField_Get();
    if ((Area_IsDungeon(temp_s1) != 0) || (Area_UsesDungeonPaks(temp_s1) != 0)) {
        if ((temp_s0 != 0) && ((*(int *)((char *)temp_s0 + 0x1AC)) != 1)) {
            Field_ReleaseResidentData();
            Field_ReleaseResidentPak();
        }
    } else if ((temp_s0 != 0) && ((*(int *)((char *)temp_s0 + 0x1AC)) == 1)) {
        Field_ReleaseResidentData();
        Field_ReleaseResidentPak();
    }
}

#ifdef __cplusplus
}
#endif
