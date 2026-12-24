#include "game/install_funcs.h"

extern "C" int sceUtilityGamedataInstallGetStatus(int, int, int, int);

int Install_QueryStatus(Install *install, int b, int c, int d)
{
    return sceUtilityGamedataInstallGetStatus((int)install, b, c, d);
}
