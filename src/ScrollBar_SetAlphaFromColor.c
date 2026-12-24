#include "game/scroll_bar.h"

typedef struct Col { unsigned char r, g, b, a; } Col;
typedef union UC { unsigned int i; Col c; } UC;


void ScrollBar_SetAlphaFromColor(ScrollBar *o, int col)
{
    UC u;
    unsigned char a;
    u.i = o->current.barColor;
    a = col >> 24;
    u.c.a = a;
    o->current.barColor = u.i;
    u.i = o->current.trackColor;
    u.c.a = a;
    o->current.trackColor = u.i;
}
