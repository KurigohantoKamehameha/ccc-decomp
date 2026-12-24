#include "game/install.h"

extern "C" int sceUtilityGamedataInstallInitStart();

extern "C" int Install_Start(Install *p0)
{
    int r0 = sceUtilityGamedataInstallInitStart();
    if (r0 != 0) {
        return 0;
    }
    p0->status = 0;
    return 0x1;
}
