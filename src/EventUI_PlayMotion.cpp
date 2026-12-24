#include "game/layout.h"
#include "game/event_ui.h"
extern "C" int Layout_TryPlayMotion(void *, int, int, int);
extern "C" int Layout_PlayMotion(void *, int, int, int);
extern "C" int EventUI_PlayMotion(EventUI *p0)
{
    if (!(p0->keepMotion != 0)) {
        int r1 = Layout_PlayMotion(((char *)&p0->layout), p0->motion, 1, 0);
        return r1;
    }
    int r0 = Layout_TryPlayMotion(((char *)&p0->layout), p0->motion, 1, 0);
    return r0;
}
