#include "game/screen_state.h"
#include "game/layout.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/layout_funcs.h"
#include "game/se_funcs.h"

extern "C" {
extern char D_089BBC48[1];
extern const ScreenStateFunc D_089BBBD0;

void DayEnd_UpdateOpen(DayEnd *dayEnd)
{
    switch (dayEnd->step) {
    case 0:
        Layout_Setup(&dayEnd->layout, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(&dayEnd->layout, D_089BBC48, 0x134000C);
        Layout_PlayMotion(&dayEnd->layout, 0, 1, 0);
        dayEnd->seHandle = Se_Play(0x1BE);
        DayEnd_SetPhase((DayEnd *)dayEnd->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dayEnd->layout) == 1 && !Se_IsPlaying(dayEnd->seHandle))
            DayEnd_SetState((ScreenState *)dayEnd->state, D_089BBBD0, 0);
        break;
    }
}
}
