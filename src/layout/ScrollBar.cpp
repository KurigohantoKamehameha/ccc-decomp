#include "game/scroll_bar.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/types.h"

void *ScrollBar_Ctor(ScrollBar *bar)
{
    ScrollBarState_Init((ScrollBarState *)bar);
    ScrollBarState_Init((ScrollBarState *)(ScrollBar *)((char *)&bar->saved));
    bar->hasSaved = 0;
    return bar;
}

void ScrollBar_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void ScrollBar_SetupEx(
    ScrollBar *bar, float height, float contentHeight, int barColor, int trackColor, float t, int e, int f)
{
    bar->current.offset = 0;
    bar->current.height = height;
    bar->current.contentHeight = contentHeight;
    bar->current.barColor = barColor;
    bar->current.trackColor = trackColor;
    bar->current.visible = 1;
    bar->current.enabled = 1;
    float from = height, to = contentHeight;
    if (!((int)from < (int)to) || t <= 0.0001f) {
        bar->current.contentHeight = from;
        to = from;
        bar->current.visible = 0;
    }
    if (to != 0)
        bar->current.ratio = from / to;
    bar->current.maxOffset = ceilf(from - 2.0f - from * bar->current.ratio + 0.5f);
    if (bar->current.maxOffset < 0.0001f)
        bar->current.maxOffset = 0;
    if (!(t <= 0)) {
        float v = bar->current.maxOffset / t;
        bar->current.step = v + v / t;
    } else
        bar->current.step = 0;
    ScrollBar_SetLayer(bar, e);
    ScrollBar_SetPriority(bar, f);
}

void ScrollBar_Release(void *arg0)
{
}

void ScrollBar_Update(BarData *arg0)
{
}

void ScrollBar_ToTop(ScrollBar *bar)
{
    bar->current.offset = 0.0f;
}

void ScrollBar_ToEnd(ScrollBar *bar)
{
    bar->current.offset = bar->current.maxOffset;
}

void ScrollBar_ScrollUp(ScrollBar *bar, int arg1)
{
    float temp_f13;

    temp_f13 = bar->current.offset - ((float)arg1 * bar->current.step);
    bar->current.offset = temp_f13;
    if (temp_f13 < 0.0f) {
        bar->current.offset = 0.0f;
    }
}

void ScrollBar_ScrollDown(ScrollBar *bar, int arg1)
{
    float temp_f12;
    float new_var;
    float temp_f13;
    temp_f12 = bar->current.maxOffset;
    temp_f13 = bar->current.offset + (((float)arg1) * bar->current.step);
    bar->current.offset = temp_f13;
    new_var = temp_f13;
    if (!(new_var <= temp_f12)) {
        bar->current.offset = temp_f12;
    }
}

struct T {
    float x, y;
    int a, b;
};

void ScrollBar_SetPos(void *dArg, const void *sArg)
{
    T *d = (T *)dArg;
    const T *s = (const T *)sArg;
    *d = *s;
}

void ScrollBar_SetBarColor(ScrollBar *bar, int barColor)
{
    bar->current.barColor = barColor;
}

typedef union UC {
    unsigned int i;
    Color c;
} UC;

void ScrollBar_SetAlpha(ScrollBar *bar, unsigned char a)
{
    UC u;
    u.i = bar->current.barColor;
    u.c.a = a;
    bar->current.barColor = u.i;
    u.i = bar->current.trackColor;
    u.c.a = a;
    bar->current.trackColor = u.i;
}

void ScrollBar_SetAlphaFromColor(ScrollBar *bar, int col)
{
    UC u;
    unsigned char a;
    u.i = bar->current.barColor;
    a = col >> 24;
    u.c.a = a;
    bar->current.barColor = u.i;
    u.i = bar->current.trackColor;
    u.c.a = a;
    bar->current.trackColor = u.i;
}

void ScrollBar_SetLayer(ScrollBar *bar, int layer)
{
    bar->current.layer = layer;
}

void ScrollBar_SetPriority(ScrollBar *bar, int priority)
{
    bar->current.priority = priority;
}

int ScrollBar_GetLayer(ScrollBar *bar)
{
    return bar->current.layer;
}

int ScrollBar_GetPriority(ScrollBar *bar)
{
    return bar->current.priority;
}

void ScrollBar_SetAdditive(ScrollBar *bar)
{
    bar->current.drawMode |= 0x100;
}

struct Snapshot {
    int word00;
    int word04;
    int word08;
    int word0C;
    float value10;
    float value14;
    float value18;
    float value1C;
    float value20;
    float value24;
    int word28;
    int word2C;
    int word30;
    int word34;
    int word38;
    int word3C;
};

void ScrollBar_SaveState(ScrollBar *state)
{
    (*(Snapshot *)&state->saved) = (*(Snapshot *)&state->current);
    state->hasSaved = 1;
}

void ScrollBar_SwapState(ScrollBar *state)
{
    Snapshot previous = (*(Snapshot *)&state->current);
    (*(Snapshot *)&state->current) = (*(Snapshot *)&state->saved);
    (*(Snapshot *)&state->saved) = previous;
}

typedef struct Vertex {
    int f0, f4, color;
    float x, y, z;
} Vertex;

extern "C" {
extern Vertex g_ScrollBarQuad[4];
}

void ScrollBar_DrawRect(ScrollBar *bar, int color, float x, float y, float dx, float dy)
{
    float base = x;
    Vertex vertices[4];
    float left = base;
    float right = dx + base;
    float top = y;
    int tint = color;
    ScrollBar *state = bar;
    float bottom = dy + y;
    memcpy(vertices, g_ScrollBarQuad, sizeof(vertices));
    vertices[0].color = tint;
    vertices[0].x = left;
    vertices[0].y = bottom;
    vertices[1].color = tint;
    vertices[1].x = right;
    vertices[1].y = bottom;
    vertices[2].color = tint;
    vertices[2].x = left;
    vertices[2].y = top;
    vertices[3].color = tint;
    vertices[3].x = right;
    void *texture = (void *)state->current.drawMode;
    vertices[3].y = top;
    Gfx_DrawPoly(
        (TexColorVertex *)vertices, (int)texture, 0, -1, state->current.layer, state->current.priority, 0.0f, 0.0f);
}
