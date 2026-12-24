#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/sg_entry_funcs.h"
#include "game/time_icon_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"

struct Surf0 {
    Pos2W pos;
    char p[0x10];
    int color;
    char q[0x20];
    virtual void v0();
    virtual void v1();
};

struct Surf : Surf0 {};

struct S {
    char p[0x50];
    char lay[0x60];
    Surf surf[3];
};
struct Info;

struct R {
    int a, b, c, d;
};

extern "C" R SgList_GetCurrent(void);

union Color {
    int word;
    unsigned char rgba[4];
};

extern "C" {
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_Draw(Layout *);
void Layout_GetPartPos(Layout *, void *, Pos2W *);
Color Layout_GetPartColorNamed(Layout *, const char *);
extern const char s_0[1], s_day_no[1];
extern const char *g_TimeIconPart;
}

struct Info {
    int a, n, c;
    unsigned char ok, busy, x, y;

    Info() {}

    ~Info() { SgEntry_Dtor((AssetSelection *)this, 2); }
};

void TimeIcon_Draw(void *sArg)
{
    S *s = (S *)sArg;
    Info st;
    *(R *)&st = SgList_GetCurrent();
    if (!st.ok)
        return;
    if (st.busy)
        return;
    Layout *lay = (Layout *)s->lay;
    int res = 0x1340038;
    int n = st.n;
    Layout_SetPartNamed(lay, s_0, res);
    Layout_SetPartNamed(lay, s_day_no, n + res);
    Layout_Draw(lay);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (void *)Layout_FindPart(lay, (int)g_TimeIconPart), &pos);
    Color c = Layout_GetPartColorNamed(lay, g_TimeIconPart);
    int v = c.word;
    for (unsigned int i = 0; i < 3; i++) {
        if ((int)i < n)
            Surface_SetResource((Surface *)&s->surf[i], 0x100015);
        else
            Surface_SetResource((Surface *)&s->surf[i], 0x100014);
        Surf *f = &s->surf[i];
        f->pos = pos;
        f->color = v;
        s->surf[i].v1();
        pos.x += 13.0f;
    }
}
