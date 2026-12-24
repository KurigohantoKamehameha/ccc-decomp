#include "game/scroll_bar.h"

typedef struct Col { unsigned char r, g, b, a; } Col;
typedef union UC { unsigned int i; Col c; } UC;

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
