#include "game/screen_state.h"
#include "game/layout.h"
#include "game/save_menu.h"
#include "game/part_id.h"
#include "game/fade_rect_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/se_funcs.h"
#include "game/layout_globals.h"
#include "game/menu_globals.h"

struct Color {
    unsigned char r, g, b, a;

    Color() {}

    Color(int x) { *(int *)this = x; }

    int V() const { return *(const int *)this; }
};

extern "C" {
extern const PartId g_SaveMenuTwoEntryParts[4], g_SaveMenuPartImages[3];
extern const char s_stm_cgr_00_00[1], s_stm_cgr_01_00[1];
extern const ScreenStateFunc SaveMenu_Update_method;
void Layout_Setup(Layout *, int, int, int, unsigned char, unsigned char);
void Layout_SetFlags(Layout *, const char *);
void Layout_SetPartPriorityNamed(Layout *, const char *, int);
int Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetLayer(Layout *, int);
int Layout_GetLayer(Layout *);
void Layout_OverridePartRgb(Layout *, int, int);
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);
void Layout_SetPriority(Layout *, int);
int Layout_IsMotionStop(Layout *);

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void SaveMenu_UpdateOpen(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        if (menu->mode)
            SaveMenu_Start();
        break;
    case 1:
        Layout_Setup(&menu->layout, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&menu->layout, (const char *)g_LayoutUseKeyOffsets);
        Layout_SetPartPriorityNamed(&menu->layout, g_MenuCursorPart, 0xE);
        if (SaveMenu_HasTwoEntries(menu)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&menu->layout, g_SaveMenuTwoEntryParts[i].name, g_SaveMenuTwoEntryParts[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&menu->layout, g_SaveMenuPartImages[i].name, g_SaveMenuPartImages[i].id);
        }
        if (menu->mode == 2 || menu->mode == 3 || menu->mode == 4)
            Layout_SetLayer(&menu->layout, 1);
        if (menu->mode == 4) {
            PopupDialog_SetLayer(&menu->dialog, Layout_GetLayer(&menu->layout));
            Se_Play(0);
            FadeRect_FadeIn(&menu->fade);
            FadeRect_SetDuration(&menu->fade, Layout_GetLayer(&menu->layout));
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
        SaveMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            SaveMenu_SetState(&menu->state, SaveMenu_Update_method, 0);
        break;
    }
}
}
