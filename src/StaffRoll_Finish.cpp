#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

struct V {
    unsigned char v;
    bool f;
};

void StaffRoll_Finish(StaffRoll *roll)
{
    struct V t;
    t.v = roll->params.f0;
    t.f = true;
    StaffRoll_SetParam(((char *)&roll->state), (const StaffRollParams *)&t);
}
