#include "game/scroll_bar.h"

extern "C" {
void ScrollBar_DrawRect(struct ScrollBar *, float, float, float, float, int);

void ScrollBar_Draw(struct ScrollBar *bar)
{
    if (!bar->current.visible)
        return;
    ScrollBar_DrawRect(bar, bar->current.x, bar->current.y, 4.0f, bar->current.height, bar->current.trackColor);
    ScrollBar_DrawRect(bar, bar->current.x + 1.0f, bar->current.y + 1.0f + bar->current.offset, 2.0f,
        (float)(int)((bar->current.height - 2.0f) * bar->current.ratio), bar->current.barColor);
}
}
