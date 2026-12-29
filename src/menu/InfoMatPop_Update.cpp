#include "game/info_mat_pop.h"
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

extern const char *g_InfoMatPopSharMtxIcon00Part;
extern const char s_mtx_lv_01[1];

inline void SetAlpha(Surf *surf, int a)
{
    int c = surf->color;
    surf->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
}

void InfoMatPop_Update(InfoMatPop *infoMatPop)
{
    InfoMatPop_CallState(((char *)&infoMatPop->state), infoMatPop);
    Layout *lay = &infoMatPop->layout;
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
    for (int i = 0; i < infoMatPop->iconCount; i++) {
        if (i == infoMatPop->iconCount - 1)
            SetAlpha((Surf *)&infoMatPop->icons[i], b.word);
        else
            SetAlpha((Surf *)&infoMatPop->icons[i], a.word);
        (*(Vec2WA *)&infoMatPop->icons[i]) = pos;
        pos.x += 14.0f;
    }
}
}
