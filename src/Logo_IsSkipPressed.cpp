#include "game/pad.h"
#include "game/logo_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Logo_IsSkipPressed(void)
{
    if (((g_Pad.btn[9].pressed == 0) & 0xFF) || ((g_Pad.btn[1].pressed == 0) & 0xFF)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
