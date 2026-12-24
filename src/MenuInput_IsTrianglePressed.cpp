#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int MenuInput_IsTrianglePressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[8].pressed == 0) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(6);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
