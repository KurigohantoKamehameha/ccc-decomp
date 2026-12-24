#include "game/vec.h"
#include "game/layout.h"
#include "game/info_mat_pop_funcs.h"
#include "game/selection_parts.h"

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

struct InfoMatPop {
    char p[0x50];
    Layout lay;
    Surf surf[4];
    char state[0x2C];
    int n;
};

extern const char *g_InfoMatPopSharMtxIcon00Part;
extern const char s_mtx_lv_01[1];
void Layout_Update(Layout *);
void Layout_GetPartPos(Layout *, void *, Vec2WA *);
Color Layout_GetPartColorNamed(Layout *, const char *);

inline void SetAlpha(Surf *s, int a)
{
    int c = s->color;
    s->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
}

void InfoMatPop_Update(InfoMatPop *infoMatPop)
{
    InfoMatPop_CallState(infoMatPop->state, infoMatPop);
    Layout *lay = &infoMatPop->lay;
    Layout_Update(lay);
    const char *name = g_InfoMatPopSharMtxIcon00Part;
    Vec2WA pos;
    pos.x = 0;
    pos.y = 0;
    Layout_GetPartPos(lay, (void *)Layout_FindPart(lay, (int)name), &pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    Color a = Layout_GetPartColorNamed(lay, name);
    Color b = Layout_GetPartColorNamed(lay, s_mtx_lv_01);
    for (int i = 0; i < infoMatPop->n; i++) {
        if (i == infoMatPop->n - 1)
            SetAlpha(&infoMatPop->surf[i], b.v);
        else
            SetAlpha(&infoMatPop->surf[i], a.v);
        infoMatPop->surf[i].pos = pos;
        pos.x += 14.0f;
    }
}
}
