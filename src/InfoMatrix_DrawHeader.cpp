#include "game/vec.h"
#include "game/layout.h"

struct __attribute__((aligned(16))) A2 : Vec2 {};

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;

    int V() const { return v; }
};

struct Sub {
    int chara;
    int scroll;
};

struct S {
    char p[0x170];
    Layout layout;
    char pad1D0[0x1054];
    Sub sub;
    char q[0x6E0];
    int texts;
    char r[0x61C0 - 0x1910];
    char scrollBar[4];
};

extern "C" {
extern int D_08A2D8B0, D_08A2D8B4, D_08A2D8B8, D_08A2D8BC, D_08A2D8C0;
extern Vec2 D_08A2D8D0, D_08A2D8E0, D_08A2D8F0, D_08A2D900, D_08A2D910;
extern float g_DefaultTextSize;
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, Vec2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Text_DrawFormattedVec(Vec2 *, Vec2 *, Vec2 *, const char *, int, int, int, int, int);
void Gfx_PushScissorRect(int, int, float, float, float, float);
void ScrollBar_SetAlphaFromColor(void *, int);
void ScrollBar_Draw(void *);
void Gfx_PushScreenScissor(int, int);
}

extern "C" void InfoMatrix_DrawHeader(void *s, const char *t0, const char *t1, const char *n0, const char *n1)
{
    if (&((S *)s)->texts) {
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
        Layout_GetPartPos(&((S *)s)->layout, Layout_FindPart(&((S *)s)->layout, n0), &pos);
        pos.x -= D_08A2D8F0.x * 0.5f;
        Color c, d;
        c = Layout_GetPartColorNamed(&((S *)s)->layout, n0);
        Text_DrawFormattedVec(&pos, &D_08A2D8D0, &D_08A2D8F0, t0, 0x1C, c.V(), 1, 0xE, 0);
        Sub *sub = &((S *)s)->sub;
        Gfx_PushScissorRect(1, 0xE, 15.0f, 47.0f, 190.0f, 429.0f);
        Layout_GetPartPos(&((S *)s)->layout, Layout_FindPart(&((S *)s)->layout, n1), &pos);
        pos.x -= D_08A2D910.x * 0.5f;
        pos.y -= sub->scroll * D_08A2D910.y;
        c = Layout_GetPartColorNamed(&((S *)s)->layout, n1);
        c.r = 0x3F;
        c.g = 0xDE;
        c.b = 0xBD;
        Text_DrawFormattedVec(&pos, &D_08A2D8D0, &D_08A2D910, t1, 0x1C, c.v, 1, 0xE, 0);
        ScrollBar_SetAlphaFromColor(((S *)s)->scrollBar, c.V());
        ScrollBar_Draw(((S *)s)->scrollBar);
        Gfx_PushScreenScissor(1, 0xE);
    }
}
