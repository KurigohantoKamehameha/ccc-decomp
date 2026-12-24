#include "game/layout_funcs.h"
#include "game/save_menu.h"
#include "game/fade_rect_funcs.h"
#include "game/save_menu_funcs.h"

extern "C" {
extern void SaveMenu_SetState(void *, const char *, int);
extern const char SaveMenu_Unload_method[1];

void SaveMenu_UpdateClose(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        if (menu->mode == 4) {
            FadeRect_FadeOut(&menu->fade);
        }
        SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout)) {
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_Unload_method, 0);
        }
        break;
    }
}
}
