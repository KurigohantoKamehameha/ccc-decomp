#include "game/layout.h"
#include "game/event_ui_funcs.h"

extern "C" int Layout_Update(Layout *);

int EventUI_Update(int p0)
{
    EventUI_CallState((const void *)(p0 + 176), (void *)p0);
    int result = Layout_Update((Layout *)(p0 + 80));
    return result;
}
