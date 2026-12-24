#include "game/funcs.h"
#include "game/protos.h"
#include "game/event_ui.h"

extern "C" void EventUI_IsMotionDone(EventUI *event)
{
    Layout_IsMotionStop(((char *)&event->layout));
}
