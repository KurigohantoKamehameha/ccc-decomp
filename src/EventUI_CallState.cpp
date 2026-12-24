#include "game/event_ui_funcs.h"

struct O;
typedef void (O::*Fn)();

void EventUI_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
