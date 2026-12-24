#include "game/scroll_bar.h"
#include "game/types.h"
#include "game/scroll_bar_funcs.h"

extern "C" {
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
}
