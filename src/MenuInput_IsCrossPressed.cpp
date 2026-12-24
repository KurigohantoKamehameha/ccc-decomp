#include "game/pad.h"

#ifdef __cplusplus
extern "C" {
#endif
int Se_Play(int, int);

int MenuInput_IsCrossPressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[10].pressed == 0) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(5, temp_a1);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
