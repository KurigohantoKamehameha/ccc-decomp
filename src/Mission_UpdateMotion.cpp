#include "game/layout.h"
#include "game/mission.h"

extern "C" {
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);

typedef struct StateHandler StateHandler;

extern void Layout_Setup(Layout *, int, int, int, unsigned char, unsigned char);
extern int Layout_IsMotionStop(Layout *);
extern void Layout_SetPartNamed(Layout *, const char *, int);

extern const char s_bg01[1];
extern const char s_font01[1];
extern const StateHandler Mission_Unload_method;
extern void Mission_SetPhase(ScreenState *, int);
extern void Mission_SetState(ScreenState *, const StateHandler *, unsigned char);

void Mission_UpdateMotion(Mission *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x43E, 0x43E, 0x272, 1, 1);
        Layout_SetPartNamed(layout, s_bg01, 0x134000C);
        if (menu->kind == 1) {
            Layout_SetPartNamed(layout, s_font01, 0x2720006);
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        Mission_SetPhase(&menu->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            Mission_SetPhase(&menu->state, 2);
        }
        break;
    case 2:
        Mission_SetState(&menu->state, &Mission_Unload_method, 0);
        break;
    }
}
}
