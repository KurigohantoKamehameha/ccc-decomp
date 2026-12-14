typedef struct Inst { char pad[0x30]; int f30; char pad2[0x5A0 - 0x34]; int f5A0; } Inst;
int sceUtilityGamedataInstallGetStatus(void);
int sceUtilityGamedataInstallShutdownStart(void);
int sceUtilityGamedataInstallUpdate(int);
int sceKernelPowerTick(int);
void Install_Update(Inst *in)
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
