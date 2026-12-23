#include "game/layout.h"

extern "C" int Layout_NegatePriorities(Layout *);
extern "C" int Layout_Draw(Layout *);
extern "C" int Layout_RestorePriorities(Layout *);
extern "C" int StaffRoll_Draw(int p0){ Layout_NegatePriorities((Layout *)(p0 + 80)); Layout_Draw((Layout *)(p0 + 80)); Layout_RestorePriorities((Layout *)(p0 + 80)); int r3 = Layout_Draw((Layout *)(p0 + 176)); return r3; }
