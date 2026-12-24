#include "game/pad.h"
extern "C" int Se_Play(int, int);

extern "C" int MenuInput_IsCirclePressed(int se)
{
    if ((((unsigned int)g_Pad.btn[9].pressed < 1) & 0xFF) == 0) {
        return 0;
    }
    Se_Play(se, (((unsigned int)g_Pad.btn[9].pressed < 1) & 0xFF));
    return 1;
}
