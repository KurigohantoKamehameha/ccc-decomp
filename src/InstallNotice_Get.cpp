#include "game/install_notice_funcs.h"

extern "C" int g_InstallNotice;

int InstallNotice_Get(void)
{
    return g_InstallNotice;
}
