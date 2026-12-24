#include "game/staff_roll.h"

extern "C" char StaffRoll_Finish_method[];
extern "C" int StaffRoll_SetState(void *, void*, int);
extern "C" int StaffRoll_ReleasePack(StaffRoll *p0){ int r0 = StaffRoll_SetState(((char *)&p0->state), (&StaffRoll_Finish_method), 0); return r0; }
