#include "game/install.h"

int sceUtilityGamedataInstallGetStatus(void);
int sceUtilityGamedataInstallShutdownStart(void);
int sceUtilityGamedataInstallUpdate(int);
int sceKernelPowerTick(int);
void Install_Update(Install *in)
{
    int st;
    if (in->f5A0 < 0) return;
    st = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (in->f30 == 0) return;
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
