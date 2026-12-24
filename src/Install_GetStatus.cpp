#include "game/install.h"
#include "game/install_funcs.h"

extern "C" {
int sceUtilityGamedataInstallGetStatus(void);
int sceKernelPowerTick(int);

void Install_GetStatus(Install *in)
{
    int st;
    if (in->status < 0)
        return;
    st = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (in->active == 0)
        return;
    switch (st) {
    case 1:
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        return;
    }
}
}
