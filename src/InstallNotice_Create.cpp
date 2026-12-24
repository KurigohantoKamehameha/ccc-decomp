#include "game/funcs.h"
extern "C" void *InstallNotice_Ctor(void *);
extern "C" void *g_InstallNotice;

extern "C" void InstallNotice_Create(void)
{
    void *r = 0;
    void *p = Mem_New(0xA0);
    if (p) {
        InstallNotice_Ctor(p);
        r = p;
    }
    g_InstallNotice = r;
}
