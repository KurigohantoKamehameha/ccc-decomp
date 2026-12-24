#include "game/layout.h"

struct __attribute__((aligned(16))) Pos { float x, y; int z, w; Pos() {} Pos(float a, float b) { x = a; y = b; } };
struct Surf0 { Pos pos; char p[0x10]; int color; char q[0x20]; virtual void v0(); virtual void v1(); };
struct Surf : Surf0 { };
struct S { char p[0x50]; char lay[0x60]; Surf surf[3]; };
struct Info;
struct R { int a, b, c, d; };
extern "C" R SgList_GetCurrent(void);
union Color { int word; unsigned char rgba[4]; };
extern "C" {
void SgEntry_Dtor(Info *, int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_Draw(Layout *);
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Pos *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Surface_SetResource(void *, int);
extern const char D_089B9EF0[1], D_089B9EF4[1];
extern const char *g_TimeIconPart;
}
struct Info { int a, n, c; unsigned char ok, busy, x, y; Info() {} ~Info() { SgEntry_Dtor(this, 2); } };
extern "C" void TimeIcon_Draw(S *s)
{
    Info st;
    *(R *)&st = SgList_GetCurrent();
    if (!st.ok)
        return;
    if (st.busy)
        return;
    Layout *lay = (Layout *)s->lay;
    int res = 0x1340038;
    int n = st.n;
    Layout_SetPartNamed(lay, D_089B9EF0, res);
    Layout_SetPartNamed(lay, D_089B9EF4, n + res);
    Layout_Draw(lay);
    Pos pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, Layout_FindPart(lay, g_TimeIconPart), &pos);
    Color c = Layout_GetPartColorNamed(lay, g_TimeIconPart);
    int v = c.word;
    for (unsigned int i = 0; i < 3; i++) {
        if ((int)i < n)
            Surface_SetResource(&s->surf[i], 0x100015);
        else
            Surface_SetResource(&s->surf[i], 0x100014);
        Surf *f = &s->surf[i];
        f->pos = pos;
        f->color = v;
        s->surf[i].v1();
        pos.x += 13.0f;
    }
}
