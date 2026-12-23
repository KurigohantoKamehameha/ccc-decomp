#include "game/layout.h"

struct __attribute__((aligned(16))) P2 { float x, y; int z, w; P2() {} P2(float a, float b) { x = a; y = b; } };
struct Lay { char p[0x40]; P2 pos; char q[0x10]; };
struct Panel { P2 pos; char q[0x40]; };
struct Shake { unsigned char on; char p[0x1F]; };
struct S { char p[0xC0]; Lay lay[2]; char q[0x360]; Panel panel[2]; char r[0x1CC]; Shake shake[2]; };
extern "C" P2 func_0885796C(S *, Shake *);
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);
inline void SetPos(Lay *l, const P2 &v) { P2 *d = &l->pos; *d = v; }
extern "C" void func_08858424(S *s)
{
    P2 pos;
    for (int i = 0; i < 2; i++) {
        if (s->shake[i].on) {
            pos = func_0885796C(s, &s->shake[i]);
            SetPos(&s->lay[i], pos);
            if (Layout_IsMotionStop(&s->lay[i]))
                s->shake[i].on = 0;
            Layout_Update(&s->lay[i]);
        }
        switch (i) {
        case 0:
            P2 a(135.0f, 256.0f);
            s->panel[i].pos = a;
            break;
        case 1:
            P2 b(290.0f, 256.0f);
            s->panel[i].pos = b;
            break;
        }
    }
}
