#include "game/event_ui.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B533C;

extern "C" StateOf<EventUIParams> *EventUIState_Ctor(StateOf<EventUIParams> *s)
{
    s->state.current = D_089B533C;
    s->state.previous = D_089B533C;
    s->state.phase = 0;
    s->params.finished = 0;
    s->params.shown = 0;
    return s;
}
