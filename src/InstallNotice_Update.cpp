#include "game/pad.h"
#include "game/install_notice.h"
#include "game/install_notice_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

void InstallNotice_Update(InstallNotice *installNotice)
{
    switch (installNotice->state) {
    case 0:
        break;
    case 1:
        installNotice->state = 2;
        break;
    case 2:
        if (Idle()) {
            Se_Play(SE_CONFIRM);
            installNotice->state = 3;
        }
        break;
    case 3:
        InstallNotice_Close(installNotice);
        break;
    }
}
