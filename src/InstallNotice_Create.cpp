#include "game/install_notice_funcs.h"
#include "game/mem_funcs.h"

extern "C" void *g_InstallNotice;

void InstallNotice_Create(void)
{
    void *r = 0;
    void *p = Mem_New(0xA0);
    if (p) {
        InstallNotice_Ctor(p);
        r = p;
    }
    g_InstallNotice = r;
}
