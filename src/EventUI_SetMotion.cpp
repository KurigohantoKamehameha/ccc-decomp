#include "game/event_ui.h"

extern "C" int EventUI_PlayMotion(EventUI *, int, int);

extern "C" int EventUI_SetMotion(EventUI *event, int motion, int p2)
{
    event->motion = motion;
    event->keepMotion = (p2 & 0xFF);
    int result = EventUI_PlayMotion(event, motion, (p2 & 0xFF));
    return result;
}
