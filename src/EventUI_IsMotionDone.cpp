#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"

int EventUI_IsMotionDone(EventUI *event)
{
    return Layout_IsMotionStop(&event->layout);
}
