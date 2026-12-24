#include "game/sg.h"

struct P { int a[5]; unsigned char b; unsigned char on; unsigned char c; unsigned char d; };

void Sg_SetParam(void *, struct P *);
void Sg_Finish(struct Sg *o){ struct P p; p.a[0] = o->params.f0; p.a[1] = o->params.f4; p.a[2] = o->params.f8; p.a[3] = o->params.fC; p.a[4] = o->params.f10; p.b = o->params.started; p.c = o->params.f16; p.d = o->params.f17; p.on = 1; Sg_SetParam(((char *)&o->state), &p); }
