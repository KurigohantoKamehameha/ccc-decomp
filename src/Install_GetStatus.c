#include "game/install.h"

int sceUtilityGamedataInstallGetStatus(void);
int sceKernelPowerTick(int);
void Install_GetStatus(Install *in)
{
    int st;
    if (in->f5A0 < 0) return;
    st = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (in->f30 == 0) return;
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
