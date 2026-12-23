#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
struct R { int a; int b; int c; int d; int e; int f; unsigned char g; };
struct S2 { char pad[0x50]; char m50[0x110 - 0x50]; char m110[0x14]; int a; int x128; int c, d, e, f; unsigned char g; char p2[0x1B4 - 0x13D]; int on; char p3[0x5D4 - 0x1B8]; int b0; int b1; int b2; };
extern "C" void MyRoom_SetParam(void *, struct R *);
extern "C" void MyRoom_SetPhase(void *, int);
extern "C" void MyRoom_OpenCostumePage(struct S2 *s)
{
    struct R r;
    r.a = s->a;
    r.b = s->x128;
    r.c = s->c;
    r.d = s->d;
    r.e = s->e;
    r.f = s->f;
    r.g = s->g;
    switch (g_Save.f8) {
    case 0:
        r.b = s->b0;
        s->on = 7;
        break;
    case 1:
        r.b = s->b2;
        s->on = 9;
        break;
    }
    MyRoom_SetParam(s->m110, &r);
    Layout_PlayMotion(s->m50, 0x13, 1, 0);
    MyRoom_SetPhase(s->m110, 0x1A);
}
