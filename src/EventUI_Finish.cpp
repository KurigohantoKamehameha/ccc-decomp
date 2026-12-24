#include "game/event_ui.h"

struct V { bool f; unsigned char v; };

extern "C" void EventUI_SetParam(void *, struct V *);
extern "C" void EventUI_Finish(struct EventUI *s)
{
    struct V t;
    t.v = s->params.f1;
    t.f = true;
    EventUI_SetParam(((char *)&s->state), &t);
}
