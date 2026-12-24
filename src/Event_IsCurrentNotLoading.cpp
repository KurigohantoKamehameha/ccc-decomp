#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Event_IsNotLoading(int);

int Event_IsCurrentNotLoading(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Event_Get();
    var_v0 = 1;
    if (temp_v0 != 0) {
        var_v0 = Event_IsNotLoading(temp_v0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
