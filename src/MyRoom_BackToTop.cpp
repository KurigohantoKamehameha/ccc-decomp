#include "game/my_room_param.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"

extern "C" void MyRoom_SetParam(void *, struct MyRoomParam *);
extern "C" void MyRoom_SetPhase(void *, int);

extern "C" void MyRoom_BackToTop(struct MyRoom *s)
{
    struct MyRoomParam r;
    r.cursor = s->param[0];
    r.glassColumn = s->param[2];
    r.glassRow = s->param[3];
    r.legColumn = s->param[4];
    r.legRow = s->param[5];
    r.finished = s->finished;
    r.nextCursor = s->params[0];
    MyRoom_SetParam(s->state, &r);
    s->page = 0;
    s->pendingResult = 7;
    Layout_PlayMotion(((char *)&s->background), 4, 1, 0);
    MyRoom_SetPhase(s->state, 1);
}
