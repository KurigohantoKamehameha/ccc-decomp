#include "game/layout_funcs.h"
#include "game/save_menu.h"

extern "C" {
extern int Layout_IsMotionStop(Layout *);
extern void FadeRect_FadeOut(void *);
extern void SaveMenu_SetState(void *, const char *, int);
extern void SaveMenu_SetPhase(void *, int);
extern const char SaveMenu_Unload_method[1];

void SaveMenu_UpdateClose(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        if (menu->mode == 4) {
            FadeRect_FadeOut(((char *)&menu->fade));
        }
        SaveMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout)) {
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_Unload_method, 0);
        }
        break;
    }
}
}
