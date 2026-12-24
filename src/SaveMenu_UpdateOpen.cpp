#include "game/layout.h"
#include "game/save_menu.h"
#include "game/part_id.h"

struct Color {
    unsigned char r, g, b, a;

    Color() {}

    Color(int x) { *(int *)this = x; }

    int V() const { return *(const int *)this; }
};

extern "C" {
extern const char *D_08A2933C, *g_MenuCursorPart;
extern const PartId D_089B90B8[4], D_089B90D8[3];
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

void SaveMenu_UpdateOpen(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        if (menu->mode)
            SaveMenu_Start();
        break;
    case 1:
        Layout_Setup(&menu->layout, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&menu->layout, D_08A2933C);
        Layout_SetPartPriorityNamed(&menu->layout, g_MenuCursorPart, 0xE);
        if (SaveMenu_HasTwoEntries(menu)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&menu->layout, D_089B90B8[i].name, D_089B90B8[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&menu->layout, D_089B90D8[i].name, D_089B90D8[i].id);
        }
        if (menu->mode == 2 || menu->mode == 3 || menu->mode == 4)
            Layout_SetLayer(&menu->layout, 1);
        if (menu->mode == 4) {
            PopupDialog_SetLayer(((char *)&menu->dialog), Layout_GetLayer(&menu->layout));
            Se_Play(0);
            FadeRect_FadeIn(((char *)&menu->fade));
            FadeRect_SetDuration(((char *)&menu->fade), Layout_GetLayer(&menu->layout));
        }
        if (!SaveMenu_CanSaveHere(menu)) {
            Color c(0xFF969696);
            int part = Layout_FindPart(&menu->layout, s_stm_cgr_00_00);
            int v = c.V();
            Layout_OverridePartRgb(&menu->layout, part, v);
            Layout_OverridePartRgb(&menu->layout, Layout_FindPart(&menu->layout, s_stm_cgr_01_00), v);
        }
        Layout_PlayMotion(&menu->layout, 0, 1, 0);
        MenuIndicator_Init(&menu->indicator);
        Layout_SetPriority(&menu->indicator, 0xE);
        Layout_SetLayer(&menu->indicator, Layout_GetLayer(&menu->layout));
        SaveMenu_SetPhase(((char *)&menu->state), 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_Update_method, 0);
        break;
    }
}
}
