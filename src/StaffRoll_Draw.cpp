#include "game/layout.h"
#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

extern "C" int Layout_NegatePriorities(Layout *);
extern "C" int Layout_Draw(Layout *);
extern "C" int Layout_RestorePriorities(Layout *);

int StaffRoll_Draw(StaffRoll *roll)
{
    Layout_NegatePriorities((Layout *)((char *)&roll->layout));
    Layout_Draw((Layout *)((char *)&roll->layout));
    Layout_RestorePriorities((Layout *)((char *)&roll->layout));
    int result = Layout_Draw((Layout *)((char *)&roll->layoutB0));
    return result;
}
