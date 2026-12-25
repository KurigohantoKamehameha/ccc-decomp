#include "game/render_task.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"

int TextTask_GetPos(RenderTask *renderTask)
{
    if (!(((TextScroll *)renderTask->param) != 0)) {
        return -1;
    }
    return ((TextScroll *)renderTask->param)->position;
}

void TextTask_SetAlign(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->align = p1;
    } else {
    }
    return;
}

void TextTask_SetFadeSpan(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->fadeSpan = p1;
    } else {
    }
    return;
}

void TextTask_SetCharDelay(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->charDelay = p1;
    } else {
    }
    return;
}

void TextTask_SetPos(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->position = p1;
    } else {
    }
    return;
}

void TextTask_SetWrap(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->wrap = p1;
    } else {
    }
    return;
}

void TextTask_SetSize(RenderTask *renderTask, int a, int b)
{
    struct TextScroll *u = ((struct TextScroll *)renderTask->param);
    if (u) {
        u->width = a;
        u->height = b;
    }
}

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
