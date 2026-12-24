#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/layout_funcs.h"
#include "game/day_end_globals.h"
}

extern "C" {
typedef struct M M;

struct M {
    int x;
};

extern const ScreenStateFunc D_089BBBC8;

extern void DayEnd_Update(DayEnd *dayEnd)
{
    M *m = ((M *)&dayEnd->state);
    DayEnd_CallState(m, dayEnd);
    if (DayEnd_IsState((ScreenState *)m, D_089BBBC0) || DayEnd_IsState((ScreenState *)m, D_089BBBC8) ||
        DayEnd_IsState((ScreenState *)m, D_089BBBD0))
        Layout_Update(&dayEnd->layout);
    if (dayEnd->finished == 1)
        DayEnd_Detach();
}
}
