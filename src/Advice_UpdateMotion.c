#include "game/layout_funcs.h"

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

typedef struct {
    char pad00[0x50];
    Layout layout;
    AssetSequence sequence;

} Menu;

extern unsigned int g_LayoutHidden;
extern int Layout_IsMotionStop(Layout *);
extern int Layout_GetFrame(Layout *);
extern void Advice_SetPhase(AssetSequence *, int);
extern void Advice_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern const StateHandler Bbc_Unload_method;

void Advice_UpdateMotion(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_PlayMotion(layout, 0, 1, 0);
        Layout_ClearFlags(layout, g_LayoutHidden);
        Advice_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_GetFrame(layout);
        if (Layout_IsMotionStop(layout)) {
            Advice_SetPhase(&menu->sequence, 2);
        }
        break;
    }
    case 2:
        Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
        break;
    }
}
