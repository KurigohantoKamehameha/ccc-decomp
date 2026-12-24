#include "game/if_model.h"

extern "C" struct IfModel *g_IfModel;

extern "C" int IfModel_IsLoaded(void)
{
    if (g_IfModel == 0)
        return 1;
    if (g_IfModel->state == 0)
        return 1;
    return 0;
}
