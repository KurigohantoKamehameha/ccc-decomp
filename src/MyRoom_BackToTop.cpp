#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"
struct R { int a; int b; int c; int d; int e; int f; unsigned char g; };

extern "C" void MyRoom_SetParam(void *, struct R *);
extern "C" void MyRoom_SetPhase(void *, int);
extern "C" void MyRoom_BackToTop(struct MyRoom *s){ struct R r; r.a = s->f124[0]; r.c = s->f124[2]; r.d = s->f124[3]; r.e = s->f124[4]; r.f = s->f124[5]; r.g = s->f13C; r.b = s->params[0]; MyRoom_SetParam(s->state, &r); s->f1B4 = 0; s->f1B8 = 7; Layout_PlayMotion(((char *)&s->background), 4, 1, 0); MyRoom_SetPhase(s->state, 1); }
