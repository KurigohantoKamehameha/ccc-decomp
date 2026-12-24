#include "game/actor.h"

union Color { struct { unsigned char r, g, b, a; }; int v; };
struct Fade {
    int state; Color from, to, cur; int time, length;
    void Step() {
        if (state != 0 && state == 1) {
            int t = time + 1; time = t; if (t < length) { int n = length * t;
                if (n > 0) {
                    float f = n;
                    cur.r = (int)(from.r + (to.r - from.r) / (float)f);
                    cur.g = (int)(from.g + (to.g - from.g) / (float)f);
                    cur.b = (int)(from.b + (to.b - from.b) / (float)f);
                    cur.a = (int)(from.a + (to.a - from.a) / (float)f);
                }
            } else {
                cur.v = to.v;
            }
        }
    }
};
struct Part : Fade { int id; };

extern "C" {
void Model_SetMaterialAlpha(void *, int, int);
void Actor_UpdatePartFades(Actor *actor)
{
    if (((Part *)actor->partFades)) {
        for (int i = 0; i < actor->partFadeCount; i++) {
            Part *p = &((Part *)actor->partFades)[i];
            p->Step();
            Model_SetMaterialAlpha(((char *)&actor->resource), p->id, p->cur.a);
        }
    }
}
}
