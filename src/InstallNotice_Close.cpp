#include "game/install_notice.h"
#include "game/game_funcs.h"
#include "game/install_notice_funcs.h"

void InstallNotice_Close(InstallNotice *installNotice)
{
    installNotice->state = 0;
    Game_SetSuspended(0);
}
