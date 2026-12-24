#include "game/event_ui.h"
#include "game/state_of.h"

extern "C" void EventUI_SetParam(StateOf<EventUIParams> *state, const EventUIParams *v)
{
    if (*v != state->params) {
        EventUIParams *params = &state->params;
        signed char finished = v->finished;
        signed char shown = v->shown;
        params->finished = finished;
        params->shown = shown;
    }
}
