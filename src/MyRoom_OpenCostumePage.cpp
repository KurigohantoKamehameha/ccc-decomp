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
    r.page = s->f124[0];
    r.f4 = s->f124[1];
    r.f8 = s->f124[2];
    r.fC = s->f124[3];
    r.f10 = s->f124[4];
    r.f14 = s->f124[5];
    r.f18 = s->f13C;
    switch (g_Save.f8) {
    case 0:
        r.f4 = s->params[7];
        s->f1B4 = 7;
        break;
    case 1:
        r.f4 = s->params[9];
        s->f1B4 = 9;
        break;
    }
    MyRoom_SetParam(s->state, &r);
    Layout_PlayMotion(((char *)&s->background), 0x13, 1, 0);
    MyRoom_SetPhase(s->state, 0x1A);
}
