#include "game/binder_funcs.h"

extern "C" void func_0896E640(void);
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelCheckCallback(void);

void Binder_WaitSwitch(void)
{
    for (;;) {
        Binder_UpdateSwitch();
        if (!Binder_IsSwitching())
            break;
        func_0896E640();
        sceKernelDelayThread(1000);
        sceKernelCheckCallback();
    }
}
