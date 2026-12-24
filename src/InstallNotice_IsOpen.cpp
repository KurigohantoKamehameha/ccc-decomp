#include "game/install_notice.h"
#include "game/install_notice_funcs.h"
extern "C" {
typedef struct InstallNotice InstallNotice;

int InstallNotice_IsOpen(InstallNotice *installNotice)
{
    int new_var;
    int r;
    r = 0;
    new_var = installNotice->state;
    switch (new_var) {
    case 0:
        new_var = r;
        return new_var;

    case 1:

    case 2:

    case 3:
        r = 1 ^ r;
        break;

    default:
        r = r;
    }

    return r;
}
}
