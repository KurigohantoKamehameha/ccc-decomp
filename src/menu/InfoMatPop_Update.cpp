#include "game/vec.h"
#include "game/layout.h"
#include "game/info_mat_pop_funcs.h"
#include "game/layout_funcs.h"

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

inline void SetAlpha(Surf *surf, int a)
{
    int c = surf->color;
    surf->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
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
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, name), (Vec2 *)&pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    LayoutColor a = Layout_GetPartColorNamed(lay, name);
    LayoutColor b = Layout_GetPartColorNamed(lay, s_mtx_lv_01);
    for (int i = 0; i < infoMatPop->n; i++) {
        if (i == infoMatPop->n - 1)
            SetAlpha(&infoMatPop->surf[i], b.word);
        else
            SetAlpha(&infoMatPop->surf[i], a.word);
        infoMatPop->surf[i].pos = pos;
        pos.x += 14.0f;
    }
}
}
