#include "game/text_scroll.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/text_task_funcs.h"

extern "C" {
typedef struct Item {
    char pad0[0x1C];
    char *text;
    char pad20[4];
    TextScroll *scroll;
} Item;

typedef struct Clock {
    int f0;
    int speed;
} Clock;

typedef struct View {
    char pad0[0xD4];
    Clock *owner;
} View;

int TextTask_Update(MobLayout *mobLayout, RenderTask *renderTask)
{
    TextScroll *sc = ((Item *)renderTask)->scroll;
    int r = 1;
    int m;
    int n;
    char *buf;
    char *text;
    if (sc == 0 || sc->position == -1)
        return r;
    sc->position += ((View *)mobLayout)->owner->speed;
    n = Text_Parse(((Item *)renderTask)->text, sc->width, sc->height, -1, -1, 0, 0, 0, 0, &n, 10);
    text = ((Item *)renderTask)->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->width, sc->height, -1, -1, 0, 0, sc->charDelay, &m, 0, 10);
    m = (m + sc->fadeSpan) << 8;
    if (sc->position >= m)
        sc->position = -1;
    return r;
}
}
