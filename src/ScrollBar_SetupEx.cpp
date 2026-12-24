#include "game/scroll_bar.h"

extern "C" {

float func_08988D40(float);
void ScrollBar_SetLayer(ScrollBar *, int);
void ScrollBar_SetPriority(ScrollBar *, int);
void ScrollBar_SetupEx(ScrollBar *bar, float height, float contentHeight, int barColor, int trackColor, float t, int e, int f)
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
    bar->current.maxOffset = func_08988D40(from - 2.0f - from * bar->current.ratio + 0.5f);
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
}
