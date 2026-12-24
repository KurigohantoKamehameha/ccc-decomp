#include "game/vec.h"
#include "game/layout.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

extern "C" {
struct Surf {
    Vec2WA pos;
    char p[0x10];
    int color;
    char q[0x2C];
};

struct S {
    char p[0x50];
    Layout lay;
    Surf surf[4];
    char state[0x2C];
    int n;
};

extern const char *g_InfoMatPopSharMtxIcon00Part;
extern const char s_mtx_lv_01[1];
void InfoMatPop_CallState(void *, S *);
void Layout_Update(Layout *);
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Vec2WA *);
Color Layout_GetPartColorNamed(Layout *, const char *);

inline void SetAlpha(Surf *s, int a)
{
    int c = s->color;
    s->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
}

void InfoMatPop_Update(S *s)
{
    InfoMatPop_CallState(s->state, s);
    Layout *lay = &s->lay;
    Layout_Update(lay);
    const char *name = g_InfoMatPopSharMtxIcon00Part;
    Vec2WA pos;
    pos.x = 0;
    pos.y = 0;
    Layout_GetPartPos(lay, Layout_FindPart(lay, name), &pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    Color a = Layout_GetPartColorNamed(lay, name);
    Color b = Layout_GetPartColorNamed(lay, s_mtx_lv_01);
    for (int i = 0; i < s->n; i++) {
        if (i == s->n - 1)
            SetAlpha(&s->surf[i], b.v);
        else
            SetAlpha(&s->surf[i], a.v);
        s->surf[i].pos = pos;
        pos.x += 14.0f;
    }
}
}
