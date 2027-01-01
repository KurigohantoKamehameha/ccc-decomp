#include "game/addr.h"
#include "game/scroll_bar.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/types.h"

extern "C" {
extern TexColorVertex g_ScrollBarQuad[4];
}

ScrollBar *ScrollBar_Ctor(ScrollBar *bar)
{
    ScrollBarState_Init(&bar->current);
    ScrollBarState_Init(&bar->saved);
    bar->hasSaved = 0;
    return bar;
}

void ScrollBar_Dtor(ScrollBar *bar, int flag)
{
    if (bar && (flag & 1))
        Mem_Free(bar);
}

void ScrollBar_SetupEx(ScrollBar *bar, float height, float contentHeight, int barColor, float itemCount, int trackColor,
    int layer, int priority)
{
    bar->current.offset = 0;
    bar->current.height = height;
    bar->current.contentHeight = contentHeight;
    bar->current.barColor = barColor;
    bar->current.trackColor = trackColor;
    bar->current.visible = 1;
    bar->current.enabled = 1;
    float visible = height, total = contentHeight;
    if (!((int)visible < (int)total) || itemCount <= 0.0001f) {
        bar->current.contentHeight = visible;
        total = visible;
        bar->current.visible = 0;
    }
    if (total != 0)
        bar->current.ratio = visible / total;
    bar->current.maxOffset = ceilf(visible - 2.0f - visible * bar->current.ratio + 0.5f);
    if (bar->current.maxOffset < 0.0001f)
        bar->current.maxOffset = 0;
    if (!(itemCount <= 0)) {
        float perItem = bar->current.maxOffset / itemCount;
        bar->current.step = perItem + perItem / itemCount;
    } else
        bar->current.step = 0;
    ScrollBar_SetLayer(bar, layer);
    ScrollBar_SetPriority(bar, priority);
}

void ScrollBar_Release(ScrollBar *bar)
{
}

void ScrollBar_Update(ScrollBar *bar)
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

void ScrollBar_ScrollUp(ScrollBar *bar, int steps)
{
    bar->current.offset -= (float)steps * bar->current.step;
    if (bar->current.offset < 0.0f)
        bar->current.offset = 0.0f;
}

void ScrollBar_ScrollDown(ScrollBar *bar, int steps)
{
    bar->current.offset += (float)steps * bar->current.step;
    if (bar->current.offset > bar->current.maxOffset)
        bar->current.offset = bar->current.maxOffset;
}

void ScrollBar_SetPos(ScrollBar *bar, const void *pos)
{
    *(Vec2W *)&bar->current = *(const Vec2W *)pos;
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

void ScrollBar_SaveState(ScrollBar *state)
{
    state->saved = state->current;
    state->hasSaved = 1;
}

void ScrollBar_SwapState(ScrollBar *state)
{
    ScrollBarState previous = state->current;
    state->current = state->saved;
    state->saved = previous;
}

void ScrollBar_DrawRect(ScrollBar *bar, float x, float y, float width, float height, int color)
{
    float base = x;
    TexColorVertex vertices[4];
    float left = base;
    float right = width + base;
    float top = y;
    int tint = color;
    ScrollBar *state = bar;
    float bottom = height + y;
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
    void *texture = (void *)AS_POINTER(state->current.drawMode);
    vertices[3].y = top;
    Gfx_DrawPoly(vertices, 0.0f, 0.0f, (Addr)texture, 0, -1, state->current.layer, state->current.priority);
}

void ScrollBar_Draw(ScrollBar *bar)
{
    if (!bar->current.visible)
        return;
    ScrollBar_DrawRect(bar, bar->current.x, bar->current.y, 4.0f, bar->current.height, bar->current.trackColor);
    ScrollBar_DrawRect(bar, bar->current.x + 1.0f, bar->current.y + 1.0f + bar->current.offset, 2.0f,
        (float)(int)((bar->current.height - 2.0f) * bar->current.ratio), bar->current.barColor);
}

void ScrollBar_Setup(ScrollBar *bar, float x, float y, float z, int b, int c)
{
    int layer = ScrollBar_GetLayer(bar);
    int priority = ScrollBar_GetPriority(bar);
    ScrollBar_SetupEx(bar, x, y, b, z, c, layer, priority);
}
