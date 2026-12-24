#include "game/save.h"
#include "game/sg_funcs.h"

extern "C" {
int Sg_GetServantImage(Sg *sg)
{
    int r = -1;
    switch (g_Save.chosenServantId) {
    case 0x11:
        r = 0x2580012;
        break;
    case 0x12:
        r = 0x2580008;
        break;
    case 0x13:
        r = 0x258001A;
        break;
    case 0x14:
        r = 0x258000A;
        break;
    }
    return r;
}
}
