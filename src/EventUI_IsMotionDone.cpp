#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"

void EventUI_IsMotionDone(EventUI *event)
{
    Layout_IsMotionStop(&event->layout);
}
