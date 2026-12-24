#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BgField_IsMapPakReady(int);

int Field_IsMapPakReady(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_IsMapPakReady(temp_v0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
