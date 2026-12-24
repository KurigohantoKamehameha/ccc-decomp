#include "game/event_ui.h"

extern "C" int EventUI_PlayMotion(EventUI*, int, int);
extern "C" int EventUI_SetMotion(EventUI *p0, int motion, int p2)
{
    p0->motion = motion;
    p0->keepMotion = (p2 & 0xFF);
    int result = EventUI_PlayMotion(p0, motion, (p2 & 0xFF));
    return result;
}
