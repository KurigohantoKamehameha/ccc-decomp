#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/option_menu.h"

#ifdef __cplusplus
extern "C" {
#endif
int OptionMenu_SetStageParts(void *);
int Binder_IsSwitching();
int Binder_UseSavedData(int);
int OptionMenu_SetState(void *, int *, int);
int OptionMenu_SetPhase(void *, int);
extern int OptionMenu_Unload_method;

void OptionMenu_UpdateClose(OptionMenu *menu)
{
    int temp_a0;

    temp_a0 = menu->state.phase;
    switch (temp_a0) {
    case 0:
        Layout_PlayMotion(((void *)((char *)&menu->layout)), 1, 1, 0);
        OptionMenu_SetPhase(((void *)((char *)&menu->state)), 1);
        Binder_UseSavedData((g_Save.config.useSavedData != 0) & 0xFF);
        break;
    case 1:
        if ((Layout_IsMotionStop(((void *)((char *)&menu->layout))) != 0) && (Binder_IsSwitching() == 0)) {
            OptionMenu_SetState(((void *)((char *)&menu->state)), &OptionMenu_Unload_method, 0);
        }
        break;
    }
    OptionMenu_SetStageParts(menu);
}

#ifdef __cplusplus
}
#endif
