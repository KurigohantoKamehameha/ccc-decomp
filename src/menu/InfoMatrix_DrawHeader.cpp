#include "game/info_matrix.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/scroll_bar_funcs.h"
#include "game/gfx_funcs.h"
#include "game/text_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/text_globals.h"

struct __attribute__((aligned(16))) A2 : Vec2 {};

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

inline int V(const Color *self)
{
    return self->v;
}

struct Sub {
    int chara;
    int scroll;
};

extern "C" {
extern int D_08A2D8B0, D_08A2D8B4, D_08A2D8B8, D_08A2D8BC, D_08A2D8C0;
extern Vec2 D_08A2D8D0, D_08A2D8E0, D_08A2D8F0, D_08A2D900, D_08A2D910;
void Layout_GetPartPos(Layout *, int, Vec2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void InfoMatrix_DrawHeader(void *s, const char *t0, const char *t1, const char *n0, const char *n1)
{
    if (&((InfoMatrix *)s)->texts[0]) {
        if (!D_08A2D8B0) {
            D_08A2D8B0 = 1;
            D_08A2D8D0.x = 1.0f;
            D_08A2D8D0.y = 1.0f;
        }
        if (!D_08A2D8B4) {
            D_08A2D8B4 = 1;
            D_08A2D8E0.x = 0.9f;
            D_08A2D8E0.y = 0.9f;
        }
        if (!D_08A2D8B8) {
            D_08A2D8B8 = 1;
            D_08A2D8F0.x = g_DefaultTextSize;
            D_08A2D8F0.y = g_DefaultTextSize + 4.0f;
        }
        if (!D_08A2D8BC) {
            D_08A2D8BC = 1;
            float x = D_08A2D8F0.x * D_08A2D8E0.x, y = D_08A2D8F0.y;
            D_08A2D900.x = x;
            D_08A2D900.y = y;
        }
        if (!D_08A2D8C0) {
            D_08A2D8C0 = 1;
            D_08A2D910.x = g_DefaultTextSize;
            D_08A2D910.y = g_DefaultTextSize + 12.0f;
        }
        A2 pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        Layout_GetPartPos(&((InfoMatrix *)s)->layout170, Layout_FindPart(&((InfoMatrix *)s)->layout170, n0), &pos);
        pos.x -= D_08A2D8F0.x * 0.5f;
        Color c, d;
        c = Layout_GetPartColorNamed(&((InfoMatrix *)s)->layout170, n0);
        Text_DrawFormattedVec(&pos, &D_08A2D8D0, &D_08A2D8F0, t0, 0x1C, V(&c), 1, 0xE, 0);
        Sub *sub = &(*(Sub *)&((InfoMatrix *)s)->params);
        Gfx_PushScissorRect(1, 0xE, 15.0f, 47.0f, 190.0f, 429.0f);
        Layout_GetPartPos(&((InfoMatrix *)s)->layout170, Layout_FindPart(&((InfoMatrix *)s)->layout170, n1), &pos);
        pos.x -= D_08A2D910.x * 0.5f;
        pos.y -= sub->scroll * D_08A2D910.y;
        c = Layout_GetPartColorNamed(&((InfoMatrix *)s)->layout170, n1);
        c.r = 0x3F;
        c.g = 0xDE;
        c.b = 0xBD;
        Text_DrawFormattedVec(&pos, &D_08A2D8D0, &D_08A2D910, t1, 0x1C, c.v, 1, 0xE, 0);
        ScrollBar_SetAlphaFromColor((ScrollBar *)(((char *)&((InfoMatrix *)s)->scrollBar)), V(&c));
        ScrollBar_Draw((ScrollBar *)(((char *)&((InfoMatrix *)s)->scrollBar)));
        Gfx_PushScreenScissor((void *)1, (void *)0xE);
    }
}
