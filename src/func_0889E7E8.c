#include "game/save.h"
int func_0889E7E8(void)
{
    int r = -1;
    switch (g_Save.f38) {
    case 0x11: r = 0x2580012; break;
    case 0x12: r = 0x2580008; break;
    case 0x13: r = 0x258001A; break;
    case 0x14: r = 0x258000A; break;
    }
    return r;
}
