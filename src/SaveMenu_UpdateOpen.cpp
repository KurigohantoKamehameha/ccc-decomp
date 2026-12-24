#include "game/layout.h"
#include "game/save_menu.h"
struct Color { unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } int V() const { return *(const int *)this; } };
struct Named { const char *name; int id; };

extern "C" {
extern const char *D_08A2933C, *g_MenuCursorPart;
extern const Named D_089B90B8[4], D_089B90D8[3];
extern const char s_stm_cgr_00_00[1], s_stm_cgr_01_00[1], SaveMenu_Update_method[1];
void SaveMenu_Start(void);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, const char *);
void Layout_SetPartPriorityNamed(Layout *, const char *, int);
int SaveMenu_HasTwoEntries(SaveMenu *);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetLayer(Layout *, int);
int Layout_GetLayer(Layout *);
void PopupDialog_SetLayer(void *, int);
int Se_Play(int);
void FadeRect_FadeIn(void *);
void FadeRect_SetDuration(void *, int);
int SaveMenu_CanSaveHere(SaveMenu *);
int Layout_FindPart(Layout *, const char *);
void Layout_OverridePartRgb(Layout *, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
void MenuIndicator_Init(void *);
void Layout_SetPriority(Layout *, int);
void SaveMenu_SetPhase(void *, int);
int Layout_IsMotionStop(Layout *);
void SaveMenu_SetState(void *, const char *, int);
void SaveMenu_UpdateOpen(SaveMenu *s)
{
    switch (s->state.phase) {
    case 0:
        if (s->mode)
            SaveMenu_Start();
        break;
    case 1:
        Layout_Setup(&s->layout, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&s->layout, D_08A2933C);
        Layout_SetPartPriorityNamed(&s->layout, g_MenuCursorPart, 0xE);
        if (SaveMenu_HasTwoEntries(s)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&s->layout, D_089B90B8[i].name, D_089B90B8[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&s->layout, D_089B90D8[i].name, D_089B90D8[i].id);
        }
        if (s->mode == 2 || s->mode == 3 || s->mode == 4)
            Layout_SetLayer(&s->layout, 1);
        if (s->mode == 4) {
            PopupDialog_SetLayer(((char *)&s->dialog), Layout_GetLayer(&s->layout));
            Se_Play(0);
            FadeRect_FadeIn(((char *)&s->fade));
            FadeRect_SetDuration(((char *)&s->fade), Layout_GetLayer(&s->layout));
        }
        if (!SaveMenu_CanSaveHere(s)) {
            Color c(0xFF969696);
            int part = Layout_FindPart(&s->layout, s_stm_cgr_00_00);
            int v = c.V();
            Layout_OverridePartRgb(&s->layout, part, v);
            Layout_OverridePartRgb(&s->layout, Layout_FindPart(&s->layout, s_stm_cgr_01_00), v);
        }
        Layout_PlayMotion(&s->layout, 0, 1, 0);
        MenuIndicator_Init(&s->indicator);
        Layout_SetPriority(&s->indicator, 0xE);
        Layout_SetLayer(&s->indicator, Layout_GetLayer(&s->layout));
        SaveMenu_SetPhase(((char *)&s->state), 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&s->layout) == 1)
            SaveMenu_SetState(((char *)&s->state), SaveMenu_Update_method, 0);
        break;
    }
}
}
