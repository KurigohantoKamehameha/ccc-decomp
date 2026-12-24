#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" void Game_SetSuspended(int);

extern "C" void InstallNotice_Open(InstallNotice *installNotice, int skip)
{
    if (!skip)
        Surface_SetResource(((char *)&installNotice->surface), 0x1340059);
    installNotice->state = 1;
    Game_SetSuspended(1);
    Se_Play(7);
}
