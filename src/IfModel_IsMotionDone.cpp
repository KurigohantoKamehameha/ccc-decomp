#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/if_model_globals.h"

struct S2 {
    int flags;
};

int IfModel_IsMotionDone(void)
{
    if (g_IfModel == 0) {
        return 0;
    }
    if (g_IfModel->state != 0xA) {
        return 0;
    }
    if ((((S2 *)g_IfModel->mob)->flags & 2) == 0) {
        return 0;
    }
    return 1;
}
