#include "game/install_notice.h"

extern "C" void func_0896C314(int);

extern "C" void InstallNotice_Close(InstallNotice *p)
{
    p->state = 0;
    func_0896C314(0);
}
