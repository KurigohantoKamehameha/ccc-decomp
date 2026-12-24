#include "game/funcs.h"
#include "game/layout.h"
#include "game/status_menu.h"

struct PartFlag {
    int part;
    int flag;
};

extern "C" PartFlag D_089BAF1C[18];
extern "C" const char *g_StatusMenuParts[24];
extern "C" char StatusMenu_UpdateMain_method[1];
extern "C" void Layout_Setup(Layout *, int, int, int, int, int);
extern "C" void Layout_SetPartNamed(Layout *, int, int);
extern "C" void Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Layout_IsMotionStop(Layout *);
extern "C" void StatusMenu_SetPhase(void *, int);
extern "C" void StatusMenu_SetState(void *, void *, int);
extern "C" void StatusMenu_SetupSurfaces(void *);
extern "C" void StatusMenu_SetupServantSurfaces(void *);
extern "C" void StatusMenu_SetupExtraSurfaces(void *);
extern "C" void MenuIndicator_Init(void *);

extern "C" void StatusMenu_UpdateOpen(StatusMenu *status)
{
    switch (status->state.phase) {
    case 0:
        unsigned char *ready = &status->params.started.v;
        if (*ready == 1)
            StatusMenu_SetPhase(&status->state, 1);
        break;
    case 1: {
        Layout *layout = &status->layout;
        Layout_Setup(layout, 0x407, 0x407, 0x136, 1, 1);
        for (unsigned int i = 0; i < 18; i++)
            Layout_SetPartNamed(layout, D_089BAF1C[i].part, D_089BAF1C[i].flag);
        for (unsigned int i = 0; i < 24; i++)
            Layout_ShowPartNamed(layout, (int)(g_StatusMenuParts[i]), 0);
        StatusMenu_SetupSurfaces(&status->player);
        StatusMenu_SetupServantSurfaces(&status->servant);
        StatusMenu_SetupExtraSurfaces(&status->extra);
        MenuIndicator_Init(&status->indicator);
        Layout_PlayMotion(layout, 4, 0, 0);
        StatusMenu_SetPhase(&status->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&status->layout) == 1) {
            status->page = 0;
            status->shownPage = 0;
            status->skillsOpen = 0;
            StatusMenu_SetState(&status->state, StatusMenu_UpdateMain_method, 0);
        }
        break;
    }
}
