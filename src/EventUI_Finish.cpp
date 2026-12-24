#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

struct V {
    bool f;
    unsigned char v;
};

void EventUI_Finish(EventUI *event)
{
    struct V t;
    t.v = event->params.shown;
    t.f = true;
    EventUI_SetParam(((char *)&event->state), (const EventUIParams *)&t);
}
