#include "game/event_ui.h"

struct V {
    bool f;
    unsigned char v;
};

extern "C" void EventUI_SetParam(void *, struct V *);

extern "C" void EventUI_Finish(struct EventUI *event)
{
    struct V t;
    t.v = event->params.shown;
    t.f = true;
    EventUI_SetParam(((char *)&event->state), &t);
}
