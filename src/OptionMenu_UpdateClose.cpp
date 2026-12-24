#include "game/screen_state.h"
#include "game/save.h"
#include "game/option_menu.h"
#include "game/binder_funcs.h"
#include "game/layout_funcs.h"
#include "game/option_menu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc OptionMenu_Unload_method;

void OptionMenu_UpdateClose(OptionMenu *menu)
{
    int temp_a0;

    temp_a0 = menu->state.phase;
    switch (temp_a0) {
    case 0:
        Layout_PlayMotion((Layout *)(void *)((char *)&menu->layout), 1, 1, 0);
        OptionMenu_SetPhase((ScreenState *)(void *)((char *)&menu->state), 1);
        Binder_UseSavedData((g_Save.config.useSavedData != 0) & 0xFF);
        break;
    case 1:
        if ((Layout_IsMotionStop((Layout *)(void *)((char *)&menu->layout)) != 0) && (Binder_IsSwitching() == 0)) {
            OptionMenu_SetState((ScreenState *)(void *)((char *)&menu->state), OptionMenu_Unload_method, 0);
        }
        break;
    }
    OptionMenu_SetStageParts(menu);
}

#ifdef __cplusplus
}
#endif
