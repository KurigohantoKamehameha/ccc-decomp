#include "game/install_notice.h"
#include "game/game_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/se_funcs.h"
#include "game/surface_funcs.h"
#include "game/se_ids.h"

void InstallNotice_Open(InstallNotice *installNotice, int skip)
{
    if (!skip)
        Surface_SetResource(&installNotice->surface, 0x1340059);
    installNotice->state = 1;
    Game_SetSuspended(1);
    Se_Play(SE_REFUSED);
}
