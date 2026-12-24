#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

void EventUI_SetMotion(EventUI *event, int motion, int p2)
{
    event->motion = motion;
    event->keepMotion = (p2 & 0xFF);
    EventUI_PlayMotion(event);
}
