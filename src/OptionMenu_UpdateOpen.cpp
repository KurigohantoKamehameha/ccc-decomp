#include "game/layout.h"
#include "game/part_id.h"

extern "C" {
#include "game/surface_setup.h"
#include "game/option_menu.h"
extern const char s_shar_32x32_00_4[1], s_shar_32x32_01_3[1], s_shar_icon_00[1], s_shar_csr_00_3[1],
    s_shar_no_01_00_2[1], s_shar_no_01_01[1], s_shar_no_01_02[1], s_shar_no_01_03[1], s_opt_csr_l[1],
    OptionMenu_UpdateMain_method[1];
extern const char *g_OptionMenuOptCsr01Part, *g_OptionMenuOptCsr02Part;
extern int D_08A2933C;
void OptionMenu_SetPhase(void *, int);
void OptionMenu_SetState(void *, const char *, int);
void OptionMenu_LoadConfig(OptionMenu *);
void Layout_Setup(void *, int, int, int, bool, bool);
void Layout_SetFlags(void *, int);
void Layout_SetLayer(void *, int);
void MenuIndicator_Init(void *);
int Layout_FindPart(void *, const char *);
int Layout_SetPart(void *, int, int);
void Layout_ShowPartImageNamed(void *, const char *, int);
void Layout_PlayMotion(void *, int, bool, int);
void Layout_ShowPart(void *, int, int);
void OptionMenu_SetStageParts(OptionMenu *);
int Layout_IsMotionStop(void *);

void OptionMenu_UpdateOpen(OptionMenu *screen)
{
    switch (screen->state.phase) {
    case 0:
        unsigned char *ready = &screen->params.started;
        if (*ready == 1)
            OptionMenu_SetPhase(&screen->state, 1);
        break;
    case 1:
        OptionMenu_LoadConfig(screen);
        Layout *l = &screen->layout;
        Layout_Setup(l, 0x415, 0x415, 0x13B, 1, 1);
        Layout_SetFlags(l, D_08A2933C);
        Layout_SetLayer(l, screen->layer);
        Layout *m = (Layout *)&screen->layoutB0;
        Layout_Setup(m, 0x416, 0x416, 0x13B, 1, 1);
        MenuIndicator_Init(&screen->indicator);
        PartId names[3] = {{s_shar_32x32_00_4, 0x134000C}, {s_shar_32x32_01_3, 0x134000C}, {s_shar_icon_00, 0x1340011}};
        for (unsigned int i = 0; i < 3; i++)
            Layout_SetPart(l, Layout_FindPart(l, names[i].name), names[i].id);
        const char *hide[8] = {s_shar_csr_00_3, s_shar_no_01_00_2, s_shar_no_01_01, s_shar_no_01_02, s_shar_no_01_03,
            s_opt_csr_l, g_OptionMenuOptCsr01Part, g_OptionMenuOptCsr02Part};
        for (unsigned int i = 0; i < 8; i++)
            Layout_ShowPartImageNamed(l, hide[i], 0);
        for (int i = 0; i < 10; i++) {
            SetupSurface(&screen->surfaces110[i], 0x13B000C, 13);
            SetupSurface(&screen->surfaces430[i], 0x13B000C, 13);
        }
        for (int i = 0; i < 2; i++)
            SetupSurface(&screen->surfaces750[i], 0x13B001B, 13);
        Layout_PlayMotion(l, 0, 1, 0);
        Layout_PlayMotion(m, 0, 1, 0);
        for (int i = 0; i < screen->layoutB0.partCount; i++)
            Layout_ShowPart(m, i, 0);
        OptionMenu_SetPhase(&screen->state, 2);
        break;
    case 2:
        OptionMenu_SetStageParts(screen);
        if (Layout_IsMotionStop(&screen->layout) == 1) {
            for (int i = 0; i < screen->layoutB0.partCount; i++)
                Layout_ShowPart(&screen->layoutB0, i, 1);
            OptionMenu_SetState(&screen->state, OptionMenu_UpdateMain_method, 0);
        }
        break;
    }
}
}
