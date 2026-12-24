#include "game/vec.h"
#include "game/model_funcs.h"

extern "C" {
typedef struct O {
    char p0[0x10];
    int a;
    int b;
    int c;
    char p1c[4];
    Vec2W d;
    Vec2W e;
    Vec2W f;
    Vec2W g;
    float s;
    float t;
    float u;
    float v;
} O;

void Model_StartUvTween(int p, int q, int a, int c, Vec2W *e, Vec2W *f, Vec2W *g, float s, float t, float u)
{
    O *o = (O *)Model_GetMaterialTween((Model *)p, (const char *)q);
    if (o) {
        o->a = a;
        o->b = 0;
        o->c = c;
        o->e = *e;
        o->f = *f;
        o->g = *g;
        o->d = o->e;
        o->s = s;
        o->t = t;
        o->u = u;
        o->v = s;
    }
}
}
