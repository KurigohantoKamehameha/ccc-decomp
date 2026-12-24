#include "game/funcs.h"
#include "game/story_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Story_IsEarly(void)
{
    int var_s0;

    var_s0 = 1;
    if (Var_Get(0) >= 0x11DA) {
        var_s0 = 0;
    }
    return var_s0;
}

#ifdef __cplusplus
}
#endif
