#include "game/funcs.h"
#include "game/protos.h"
#include "game/event_ui.h"
extern "C" void EventUI_IsMotionDone(EventUI *s)
{
    Layout_IsMotionStop(((char *)&s->layout));
}
