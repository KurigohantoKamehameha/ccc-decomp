#include "game/install_notice.h"

extern "C" void Game_SetSuspended(int);

extern "C" void InstallNotice_Close(InstallNotice *installNotice)
{
    installNotice->state = 0;
    Game_SetSuspended(0);
}
