#include "game/install.h"
#include "game/install_funcs.h"

extern "C" {
int sceUtilityGamedataInstallGetStatus(void);
int sceUtilityGamedataInstallShutdownStart(void);
int sceUtilityGamedataInstallUpdate(int);
int sceKernelPowerTick(int);

void Install_Update(Install *in)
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
    case 3:
        sceUtilityGamedataInstallShutdownStart();
        break;
    case 0:
    case 4:
        break;
    case 2:
        sceUtilityGamedataInstallUpdate(2);
        break;
    }
}
}
