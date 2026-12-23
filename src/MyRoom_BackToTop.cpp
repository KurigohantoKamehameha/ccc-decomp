#include "game/funcs.h"
#include "game/protos.h"
struct R { int a; int b; int c; int d; int e; int f; unsigned char g; };
struct S2 { char pad[0x50]; char m50[0x110 - 0x50]; char m110[0x14]; int a; int x128; int c, d, e, f; unsigned char g; char p2[0x1B4 - 0x13D]; int on; int on2; char p3[0x5B8 - 0x1BC]; int b; };
extern "C" void MyRoom_SetParam(void *, struct R *);
extern "C" void MyRoom_SetPhase(void *, int);
extern "C" void MyRoom_BackToTop(struct S2 *s){ struct R r; r.a = s->a; r.c = s->c; r.d = s->d; r.e = s->e; r.f = s->f; r.g = s->g; r.b = s->b; MyRoom_SetParam(s->m110, &r); s->on = 0; s->on2 = 7; Layout_PlayMotion(s->m50, 4, 1, 0); MyRoom_SetPhase(s->m110, 1); }
