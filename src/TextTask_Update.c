#include "game/funcs.h"
typedef struct Scroll { int align; int fadeSpan; int charDelay; int position; int wrap; int width; int height; } Scroll;
typedef struct Item { char pad0[0x1C]; char *text; char pad20[4]; Scroll *scroll; } Item;
typedef struct Clock { int f0; int speed; } Clock;
typedef struct View { char pad0[0xD4]; Clock *owner; } View;
int TextTask_Update(View *v, Item *it)
{
    Scroll *sc = it->scroll;
    int r = 1;
    int m;
    int n;
    char *buf;
    char *text;
    if (sc == 0 || sc->position == -1)
        return r;
    sc->position += v->owner->speed;
    n = Text_Parse(it->text, sc->width, sc->height, -1, -1, 0, 0, 0, 0, &n, 10);
    text = it->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->width, sc->height, -1, -1, 0, 0, sc->charDelay, &m, 0, 10);
    m = (m + sc->fadeSpan) << 8;
    if (sc->position >= m)
        sc->position = -1;
    return r;
}
