#include "game/text_scroll.h"
#include "game/dialog_box_funcs.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"

extern "C" {
typedef struct Item {
    char pad0[0x1C];
    char *text;
    char pad20[4];
    TextScroll *scroll;
    char pad28[0x38 - 0x28];
    float x;
    char pad3C[0x58 - 0x3C];
    float y;
} Item;

int DialogBox_DrawFullScreenArrow(void *script, Item *renderTask, float *x, float *y)
{
    TextScroll *sc = renderTask->scroll;
    int m;
    int w;
    int h;
    int n;
    char *buf;
    char *text;
    n = Text_Parse(renderTask->text, sc->width, sc->height, -1, -1, 0, 0, 0, 0, &n, 10);
    text = renderTask->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->width, sc->height, -1, -1, &w, &h, sc->charDelay, &m, 0, sc->width);
    if (sc->align & 2) {
        w >>= 1;
        *x = renderTask->x + w;
    } else {
        *x = renderTask->x + w;
    }
    if (sc->align & 4) {
        *y = renderTask->y;
        *y -= (h * 14) >> 1;
        *y += h * sc->height;
    } else {
        *y = renderTask->y + h * sc->height;
    }
    return 1;
}
}
