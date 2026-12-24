#include "game/layout.h"

struct Color { unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } int V() const { return *(const int *)this; } };
struct Named { const char *name; int id; };
struct S { char p[0x50]; Layout lay; Layout ind; char f110[0x3C]; char seq[0x10]; int f15C; char q[0x10]; char f170[0x130]; int f2A0; };
extern "C" {
extern const char *D_08A2933C, *g_MenuCursorPart;
extern const Named D_089B90B8[4], D_089B90D8[3];
extern const char s_stm_cgr_00_00[1], s_stm_cgr_01_00[1], SaveMenu_Update_method[1];
void SaveMenu_Start(void);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, const char *);
void Layout_SetPartPriorityNamed(Layout *, const char *, int);
int SaveMenu_HasTwoEntries(S *);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetLayer(Layout *, int);
int Layout_GetLayer(Layout *);
void PopupDialog_SetSelection(void *, int);
int Se_Play(int);
void FadeRect_FadeIn(void *);
void FadeRect_SetDuration(void *, int);
int SaveMenu_CanSaveHere(S *);
int Layout_FindPart(Layout *, const char *);
void Layout_OverridePartRgb(Layout *, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
void MenuIndicator_Init(void *);
void Layout_SetPriority(Layout *, int);
void SaveMenu_SetPhase(void *, int);
int Layout_IsMotionStop(Layout *);
void SaveMenu_SetState(void *, const char *, int);
void SaveMenu_UpdateOpen(S *s)
{
    switch (s->f15C) {
    case 0:
        if (s->f2A0)
            SaveMenu_Start();
        break;
    case 1:
        Layout_Setup(&s->lay, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&s->lay, D_08A2933C);
        Layout_SetPartPriorityNamed(&s->lay, g_MenuCursorPart, 0xE);
        if (SaveMenu_HasTwoEntries(s)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&s->lay, D_089B90B8[i].name, D_089B90B8[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&s->lay, D_089B90D8[i].name, D_089B90D8[i].id);
        }
        if (s->f2A0 == 2 || s->f2A0 == 3 || s->f2A0 == 4)
            Layout_SetLayer(&s->lay, 1);
        if (s->f2A0 == 4) {
            PopupDialog_SetSelection(s->f170, Layout_GetLayer(&s->lay));
            Se_Play(0);
            FadeRect_FadeIn(s->f110);
            FadeRect_SetDuration(s->f110, Layout_GetLayer(&s->lay));
        }
        if (!SaveMenu_CanSaveHere(s)) {
            Color c(0xFF969696);
            int part = Layout_FindPart(&s->lay, s_stm_cgr_00_00);
            int v = c.V();
            Layout_OverridePartRgb(&s->lay, part, v);
            Layout_OverridePartRgb(&s->lay, Layout_FindPart(&s->lay, s_stm_cgr_01_00), v);
        }
        Layout_PlayMotion(&s->lay, 0, 1, 0);
        MenuIndicator_Init(&s->ind);
        Layout_SetPriority(&s->ind, 0xE);
        Layout_SetLayer(&s->ind, Layout_GetLayer(&s->lay));
        SaveMenu_SetPhase(s->seq, 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&s->lay) == 1)
            SaveMenu_SetState(s->seq, SaveMenu_Update_method, 0);
        break;
    }
}
}
