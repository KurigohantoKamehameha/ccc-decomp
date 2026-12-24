#include "game/scroll_bar.h"

void ScrollBar_DrawRect(struct ScrollBar *, float, float, float, float, int);
void ScrollBar_Draw(struct ScrollBar *o){ if (!o->current.visible) return; ScrollBar_DrawRect(o, o->current.x, o->current.y, 4.0f, o->current.height, o->current.trackColor); ScrollBar_DrawRect(o, o->current.x + 1.0f, o->current.y + 1.0f + o->current.offset, 2.0f, (float)(int)((o->current.height - 2.0f) * o->current.ratio), o->current.barColor); }
