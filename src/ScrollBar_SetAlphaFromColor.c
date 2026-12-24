#include "game/scroll_bar.h"

typedef struct Col { unsigned char r, g, b, a; } Col;
typedef union UC { unsigned int i; Col c; } UC;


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
