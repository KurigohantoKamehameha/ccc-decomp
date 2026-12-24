#include "game/funcs.h"
typedef struct Scroll { unsigned int flags; int fadeSpan; int charDelay; int position; int wrap; int width; int height; } Scroll;
typedef struct Item { char pad0[0x1C]; char *text; char pad20[4]; Scroll *scroll; char pad28[0x38 - 0x28]; float x; char pad3C[0x58 - 0x3C]; float y; } Item;
int DialogBox_DrawFullScreenArrow(void *v, Item *it, float *x, float *y)
{
    Scroll *sc = it->scroll;
    int m;
    int w;
    int h;
    int n;
    char *buf;
    char *text;
    n = Text_Parse(it->text, sc->width, sc->height, -1, -1, 0, 0, 0, 0, &n, 10);
    text = it->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->width, sc->height, -1, -1, &w, &h, sc->charDelay, &m, 0, sc->width);
    if (sc->flags & 2) {
        w >>= 1;
        *x = it->x + w;
    } else {
        *x = it->x + w;
    }
    if (sc->flags & 4) {
        *y = it->y;
        *y -= (h * 14) >> 1;
        *y += h * sc->height;
    } else {
        *y = it->y + h * sc->height;
    }
    return 1;
}
