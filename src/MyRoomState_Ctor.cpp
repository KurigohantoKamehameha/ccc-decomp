#include "game/my_room_param.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089BD0B8;

extern "C" StateOf<MyRoomParam> *MyRoomState_Ctor(StateOf<MyRoomParam> *s)
{
    s->state.current = D_089BD0B8;
    s->state.previous = D_089BD0B8;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.nextCursor = 0;
    s->params.glassColumn = 0;
    s->params.glassRow = 0;
    s->params.legColumn = 0;
    s->params.legRow = 0;
    s->params.finished = 0;
    return s;
}
