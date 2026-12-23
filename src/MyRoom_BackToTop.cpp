#include "game/my_room_param.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"

extern "C" void MyRoom_SetParam(void *, struct MyRoomParam *);
extern "C" void MyRoom_SetPhase(void *, int);
extern "C" void MyRoom_BackToTop(struct MyRoom *s){ struct MyRoomParam r; r.page = s->f124[0]; r.f8 = s->f124[2]; r.fC = s->f124[3]; r.f10 = s->f124[4]; r.f14 = s->f124[5]; r.f18 = s->f13C; r.f4 = s->params[0]; MyRoom_SetParam(s->state, &r); s->f1B4 = 0; s->f1B8 = 7; Layout_PlayMotion(((char *)&s->background), 4, 1, 0); MyRoom_SetPhase(s->state, 1); }
