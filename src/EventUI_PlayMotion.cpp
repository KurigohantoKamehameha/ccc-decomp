#include "game/layout.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
extern "C" int Layout_TryPlayMotion(void *, int, int, int);
extern "C" int Layout_PlayMotion(void *, int, int, int);

int EventUI_PlayMotion(EventUI *event)
{
    if (!(event->keepMotion != 0)) {
        int r1 = Layout_PlayMotion(((char *)&event->layout), event->motion, 1, 0);
        return r1;
    }
    int r0 = Layout_TryPlayMotion(((char *)&event->layout), event->motion, 1, 0);
    return r0;
}
