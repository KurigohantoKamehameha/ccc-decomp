#include "game/install.h"
#include "game/install_funcs.h"

extern "C" int sceUtilityGamedataInstallInitStart();

int Install_Start(Install *p0)
{
    int r0 = sceUtilityGamedataInstallInitStart();
    if (r0 != 0) {
        return 0;
    }
    p0->status = 0;
    return 0x1;
}
