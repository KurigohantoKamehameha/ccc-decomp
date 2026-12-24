#include "game/install.h"

extern "C" int Install_QueryStatus(Install *, int);

extern "C" int Install_IsInstalled(Install *p0)
{
    if (p0->status < 0) {
        return 0;
    }
    int r0 = Install_QueryStatus(p0, p0->status);
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}
