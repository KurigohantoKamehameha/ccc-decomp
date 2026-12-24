#include "game/if_model.h"


struct S2 { int f0; };
extern "C" IfModel* g_IfModel;
extern "C" int IfModel_IsMotionDone(void)
{
    if (g_IfModel == 0) {
        return 0;
    }
    if (g_IfModel->state != 0xA) {
        return 0;
    }
    if ((((S2 *)g_IfModel->mob)->f0 & 2) == 0) {
        return 0;
    }
    return 1;
}
