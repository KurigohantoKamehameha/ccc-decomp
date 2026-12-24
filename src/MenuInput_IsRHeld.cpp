#include "game/pad.h"
#include "game/menu_input_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int MenuInput_IsRHeld(void)
{
    int var_a1;

    var_a1 = 0;
    if ((g_Pad.btn[7].pressed == 0) || (g_Pad.btn[7].pressed == 1)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
