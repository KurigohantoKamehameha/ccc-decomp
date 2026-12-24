#include "game/event_ui.h"
#include "game/state_of.h"

extern "C" void EventUI_SetParam(void *state, const EventUIParams *eventUIParams)
{
    if (*eventUIParams != ((StateOf<EventUIParams> *)state)->params) {
        EventUIParams *params = &((StateOf<EventUIParams> *)state)->params;
        signed char finished = eventUIParams->finished;
        signed char shown = eventUIParams->shown;
        params->finished = finished;
        params->shown = shown;
    }
}
