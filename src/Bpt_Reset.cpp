#include "game/bpt.h"

extern "C" int Task_SetEnabled(Bpt*, int);
extern "C" int Bpt_Reset(Bpt* p0){ p0->f5C = 0; int r0 = Task_SetEnabled(p0, 0); return r0; }
