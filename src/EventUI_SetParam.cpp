#include "game/event_ui.h"
#include "game/state_of.h"

extern "C" void EventUI_SetParam(StateOf<EventUIParams> *state, const EventUIParams *v)
{
    if (*v != state->params) {
        EventUIParams *params = &state->params;
        signed char finished = v->finished;
        signed char f1 = v->f1;
        params->finished = finished;
        params->f1 = f1;
    }
}
