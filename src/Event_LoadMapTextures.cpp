#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Event_IsPakReady();

int Event_LoadMapTextures(int *arg0)
{
    if (Event_IsPakReady() != 0) {
        if (BgField_IsCurrentServantName() != 0) {
            Field_LoadMapTextures(BgField_GetId());
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
