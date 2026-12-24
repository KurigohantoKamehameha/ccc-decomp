#include "game/vec.h"
#include "game/actor_funcs.h"

struct V {
    float x, y, z;
    int w;

    V() {}

    V(float a, float b, float c) : x(a), y(b), z(c) {}

    V(const Vec3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct A {
    char p[0xA40];
    V pos;
};

struct G {
    char p[0x330];
    Vec3 pos;
    char q[0x3BC - 0x33C];
    int kind;
};

extern "C" G *g_Camera;
extern "C" int BgField_IsDrawStep(void);
extern "C" void BgField_DrawCurrentAnimated(V *);

extern "C" void BgField_DrawAnimatedParts(int arg0)
{
    V v(0.0f, 0.0f, 0.0f);
    A *a = (A *)Actor_FindByKind(g_Camera->kind);
    if (a)
        v = a->pos;
    else
        v = V(g_Camera->pos);
    if (BgField_IsDrawStep())
        BgField_DrawCurrentAnimated(&v);
}
