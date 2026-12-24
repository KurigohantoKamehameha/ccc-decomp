#include "game/scroll_bar.h"

extern "C" {

float func_08988D40(float);
void ScrollBar_SetLayer(ScrollBar *, int);
void ScrollBar_SetPriority(ScrollBar *, int);
void ScrollBar_SetupEx(ScrollBar *s, float a, float b, int c, int d, float t, int e, int f)
{
    s->current.offset = 0;
    s->current.height = a;
    s->current.contentHeight = b;
    s->current.barColor = c;
    s->current.trackColor = d;
    s->current.visible = 1;
    s->current.enabled = 1;
    float from = a, to = b;
    if (!((int)from < (int)to) || t <= 0.0001f) {
        s->current.contentHeight = from;
        to = from;
        s->current.visible = 0;
    }
    if (to != 0)
        s->current.ratio = from / to;
    s->current.maxOffset = func_08988D40(from - 2.0f - from * s->current.ratio + 0.5f);
    if (s->current.maxOffset < 0.0001f)
        s->current.maxOffset = 0;
    if (!(t <= 0)) {
        float v = s->current.maxOffset / t;
        s->current.step = v + v / t;
    } else
        s->current.step = 0;
    ScrollBar_SetLayer(s, e);
    ScrollBar_SetPriority(s, f);
}
}
