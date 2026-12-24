#include "game/install.h"
#include "game/install_funcs.h"

void Install_SetParentalLevel(Install *p0, int p1)
{
    p0->parentalLevel = (p1 & 0xFFFF);
}
