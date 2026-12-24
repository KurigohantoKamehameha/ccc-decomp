#include "game/layout.h"

extern "C" {
#include "game/surface_setup.h"
struct Named { const char *name; int id; };
struct S { char p[0x50]; Layout l0; char l1[0x24]; int optionCount; char q[0x38]; Surface a[10], b[10], c[2]; char indicator[0x6C]; char seq[0x10]; int state; unsigned char started; char r[0x47]; int layer; };
extern const char s_shar_32x32_00_4[1], s_shar_32x32_01_3[1], s_shar_icon_00[1], s_shar_csr_00_3[1], s_shar_no_01_00_2[1], s_shar_no_01_01[1], s_shar_no_01_02[1], s_shar_no_01_03[1], s_opt_csr_l[1], OptionMenu_UpdateMain_method[1];
extern const char *g_OptionMenuOptCsr01Part, *g_OptionMenuOptCsr02Part; extern int D_08A2933C;
void OptionMenu_SetPhase(void *, int); void OptionMenu_SetState(void *, const char *, int); void OptionMenu_LoadConfig(S *); void Layout_Setup(void *, int, int, int, bool, bool); void Layout_SetFlags(void *, int); void Layout_SetLayer(void *, int); void MenuIndicator_Init(void *);
int Layout_FindPart(void *, const char *); int Layout_SetPart(void *, int, int); void Layout_ShowPartImageNamed(void *, const char *, int); void Layout_PlayMotion(void *, int, bool, int); void Layout_ShowPart(void *, int, int); void OptionMenu_SetStageParts(S *); int Layout_IsMotionStop(void *);
void OptionMenu_UpdateOpen(S *screen)
{
    switch (screen->state) {
    case 0:
        unsigned char *ready = &screen->started;
        if (*ready == 1)
            OptionMenu_SetPhase(screen->seq, 1);
        break;
    case 1:
        OptionMenu_LoadConfig(screen);
        Layout *l = &screen->l0;
        Layout_Setup(l, 0x415, 0x415, 0x13B, 1, 1);
        Layout_SetFlags(l, D_08A2933C);
        Layout_SetLayer(l, screen->layer);
        Layout *m = (Layout *)screen->l1;
        Layout_Setup(m, 0x416, 0x416, 0x13B, 1, 1);
        MenuIndicator_Init(screen->indicator);
        Named names[3] = { { s_shar_32x32_00_4, 0x134000C }, { s_shar_32x32_01_3, 0x134000C }, { s_shar_icon_00, 0x1340011 } };
        for (unsigned int i = 0; i < 3; i++)
            Layout_SetPart(l, Layout_FindPart(l, names[i].name), names[i].id);
        const char *hide[8] = { s_shar_csr_00_3, s_shar_no_01_00_2, s_shar_no_01_01, s_shar_no_01_02, s_shar_no_01_03, s_opt_csr_l, g_OptionMenuOptCsr01Part, g_OptionMenuOptCsr02Part };
        for (unsigned int i = 0; i < 8; i++)
            Layout_ShowPartImageNamed(l, hide[i], 0);
        for (int i = 0; i < 10; i++) {
            SetupSurface(&screen->a[i], 0x13B000C, 13);
            SetupSurface(&screen->b[i], 0x13B000C, 13);
        }
        for (int i = 0; i < 2; i++)
            SetupSurface(&screen->c[i], 0x13B001B, 13);
        Layout_PlayMotion(l, 0, 1, 0);
        Layout_PlayMotion(m, 0, 1, 0);
        for (int i = 0; i < screen->optionCount; i++)
            Layout_ShowPart(m, i, 0);
        OptionMenu_SetPhase(screen->seq, 2);
        break;
    case 2:
        OptionMenu_SetStageParts(screen);
        if (Layout_IsMotionStop(&screen->l0) == 1) {
            for (int i = 0; i < screen->optionCount; i++)
                Layout_ShowPart(screen->l1, i, 1);
            OptionMenu_SetState(screen->seq, OptionMenu_UpdateMain_method, 0);
        }
        break;
    }
}
}
