#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" void Game_SetSuspended(int);

extern "C" void InstallNotice_Open(InstallNotice *o, int skip)
{
    if (!skip)
        Surface_SetResource(((char *)&o->surface), 0x1340059);
    o->state = 1;
    Game_SetSuspended(1);
    Se_Play(7);
}
