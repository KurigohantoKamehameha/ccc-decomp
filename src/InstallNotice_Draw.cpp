#include "game/install_notice_funcs.h"
#include "game/surface_funcs.h"

void InstallNotice_Draw(char *p)
{
    if (InstallNotice_IsOpen((InstallNotice *)p))
        Surface_Draw((Surface *)(p + 0x50));
}
