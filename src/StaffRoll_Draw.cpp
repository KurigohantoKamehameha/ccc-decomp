#include "game/layout.h"
#include "game/staff_roll.h"

extern "C" int Layout_NegatePriorities(Layout *);
extern "C" int Layout_Draw(Layout *);
extern "C" int Layout_RestorePriorities(Layout *);
extern "C" int StaffRoll_Draw(StaffRoll *p0){ Layout_NegatePriorities((Layout *)((char *)&p0->layout)); Layout_Draw((Layout *)((char *)&p0->layout)); Layout_RestorePriorities((Layout *)((char *)&p0->layout)); int r3 = Layout_Draw((Layout *)((char *)&p0->layoutB0)); return r3; }
