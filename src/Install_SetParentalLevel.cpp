#include "game/install.h"

extern "C" void Install_SetParentalLevel(Install *p0, int p1)
{
    p0->parentalLevel = (p1 & 0xFFFF);
}
