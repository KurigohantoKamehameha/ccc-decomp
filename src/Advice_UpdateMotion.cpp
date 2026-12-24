#include "game/layout_funcs.h"
#include "game/advice.h"

extern "C" {
typedef struct StateHandler StateHandler;

extern unsigned int g_LayoutHidden;
extern int Layout_IsMotionStop(Layout *);
extern int Layout_GetFrame(Layout *);
extern void Advice_SetPhase(ScreenState *, int);
extern void Advice_SetState(ScreenState *, const StateHandler *, unsigned char);
extern const StateHandler Bbc_Unload_method;

void Advice_UpdateMotion(Advice *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_PlayMotion(layout, 0, 1, 0);
        Layout_ClearFlags(layout, g_LayoutHidden);
        Advice_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_GetFrame(layout);
        if (Layout_IsMotionStop(layout)) {
            Advice_SetPhase(&menu->state, 2);
        }
        break;
    }
    case 2:
        Advice_SetState(&menu->state, &Bbc_Unload_method, 0);
        break;
    }
}
}
