#include "game/my_room_param.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/my_room.h"

extern "C" void MyRoom_SetParam(void *, struct MyRoomParam *);
extern "C" void MyRoom_SetPhase(void *, int);

extern "C" void MyRoom_OpenCostumePage(struct MyRoom *s)
{
    struct MyRoomParam r;
    r.cursor = s->param[0];
    r.nextCursor = s->param[1];
    r.glassColumn = s->param[2];
    r.glassRow = s->param[3];
    r.legColumn = s->param[4];
    r.legRow = s->param[5];
    r.finished = s->finished;
    switch (g_Save.playerId) {
    case 0:
        r.nextCursor = s->params[7];
        s->page = 7;
        break;
    case 1:
        r.nextCursor = s->params[9];
        s->page = 9;
        break;
    }
    MyRoom_SetParam(s->state, &r);
    Layout_PlayMotion(((char *)&s->background), 0x13, 1, 0);
    MyRoom_SetPhase(s->state, 0x1A);
}
