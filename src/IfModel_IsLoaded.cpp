#include "game/if_model.h"
#include "game/if_model_funcs.h"

extern "C" struct IfModel *g_IfModel;

int IfModel_IsLoaded(void)
{
    if (g_IfModel == 0)
        return 1;
    if (g_IfModel->state == 0)
        return 1;
    return 0;
}
