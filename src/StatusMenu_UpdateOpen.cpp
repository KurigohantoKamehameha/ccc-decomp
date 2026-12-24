#include "game/funcs.h"
#include "game/layout.h"
struct PartFlag {
    int part;
    int flag;
};
struct Status {
    char pad0[0x50];
    Layout layout;
    char fB0[0x2B0];
    char f360[0x7B0];
    char fB10[0x410];
    char fF20[0x6C];
    char task[0x10];
    int state;
    unsigned char ready;
    char padFA1[3];
    int fFA4;
    int fFA8;
    int fFAC;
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

extern "C" void StatusMenu_UpdateOpen(Status *s)
{
    switch (s->state) {
    case 0:
        unsigned char *ready = &s->ready;
        if (*ready == 1) StatusMenu_SetPhase(s->task, 1);
        break;
    case 1: {
        Layout *layout = &s->layout;
        Layout_Setup(layout, 0x407, 0x407, 0x136, 1, 1);
        for (unsigned int i = 0; i < 18; i++) Layout_SetPartNamed(layout, D_089BAF1C[i].part, D_089BAF1C[i].flag);
        for (unsigned int i = 0; i < 24; i++) Layout_ShowPartNamed(layout, (int)(g_StatusMenuParts[i]), 0);
        StatusMenu_SetupSurfaces(s->fB0);
        StatusMenu_SetupServantSurfaces(s->f360);
        StatusMenu_SetupExtraSurfaces(s->fB10);
        MenuIndicator_Init(s->fF20);
        Layout_PlayMotion(layout, 4, 0, 0);
        StatusMenu_SetPhase(s->task, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&s->layout) == 1) {
            s->fFA4 = 0;
            s->fFA8 = 0;
            s->fFAC = 0;
            StatusMenu_SetState(s->task, StatusMenu_UpdateMain_method, 0);
        }
        break;
    }
}
