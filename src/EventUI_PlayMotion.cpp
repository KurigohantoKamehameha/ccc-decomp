#include "game/layout.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
extern "C" int Layout_TryPlayMotion(void *, int, int, int);
extern "C" int Layout_PlayMotion(void *, int, int, int);

void EventUI_PlayMotion(EventUI *event)
{
    if (!(event->keepMotion != 0)) {
        Layout_PlayMotion(((char *)&event->layout), event->motion, 1, 0);
        return;
    }
    Layout_TryPlayMotion(((char *)&event->layout), event->motion, 1, 0);
}
