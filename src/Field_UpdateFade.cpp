#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Field_UpdateFade(void)
{
    int temp_v0;

    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        return FieldScene_UpdateFade((FieldScene *)temp_v0);
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
