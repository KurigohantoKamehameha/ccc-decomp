#include "game/staff_roll.h"

extern "C" char StaffRoll_LoadAssets_method[];
extern "C" int StaffRoll_SetState(void *, void*, int);
extern "C" int StaffRoll_LoadPack(StaffRoll *p0){ int r0 = StaffRoll_SetState(((char *)&p0->state), (&StaffRoll_LoadAssets_method), 0); return r0; }
