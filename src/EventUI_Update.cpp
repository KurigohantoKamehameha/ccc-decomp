#include "game/layout.h"

extern "C" int EventUI_CallState(int, int);
extern "C" int Layout_Update(Layout *);

extern "C" int EventUI_Update(int p0)
{
    EventUI_CallState((p0 + 176), p0);
    int result = Layout_Update((Layout *)(p0 + 80));
    return result;
}
