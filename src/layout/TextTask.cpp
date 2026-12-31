#include "game/ref.h"
#include "game/render_task.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"
#ifdef CCC_PORT
#include "reading.h"
#include "text_lines.h"
#define TASK_TEXT ((char *)TextLines_Get(renderTask))
#else
#define TASK_TEXT ((char *)(((RenderTask *)renderTask)->data))
#endif

int TextTask_GetPos(RenderTask *renderTask)
{
    if (!((renderTask->param) != 0)) {
        return -1;
    }
    return ((TextScroll *)renderTask->param)->position;
}

void TextTask_SetAlign(RenderTask *renderTask, int align)
{
    if ((renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->align = align;
    } else {
    }
}

void TextTask_SetFadeSpan(RenderTask *renderTask, int fadeSpan)
{
    if ((renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->fadeSpan = fadeSpan;
    } else {
    }
}

void TextTask_SetCharDelay(RenderTask *renderTask, int charDelay)
{
    if ((renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->charDelay = charDelay;
    } else {
    }
}

void TextTask_SetPos(RenderTask *renderTask, int position)
{
    if ((renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->position = position;
#ifdef CCC_PORT
        if (position == -1)
            Reading_EndText();
#endif
    } else {
    }
}

void TextTask_SetWrap(RenderTask *renderTask, int wrap)
{
    if ((renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->wrap = wrap;
    } else {
    }
}

void TextTask_SetSize(RenderTask *renderTask, int width, int height)
{
    struct TextScroll *scroll = ((struct TextScroll *)renderTask->param);
    if (scroll) {
        scroll->width = width;
        scroll->height = height;
    }
}

typedef struct Clock {
    int f0;
    int speed;
} Clock;

typedef struct View {
    char pad0[0xD4];
    REF(Clock) owner;
} View;

int TextTask_Update(MobLayout *mobLayout, RenderTask *renderTask)
{
    TextScroll *scroll = (TextScroll *)(((RenderTask *)renderTask)->param);
    int result = 1;
    int endTime;
    int length;
    char *buf;
    char *text;
    if (scroll == 0 || scroll->position == -1)
        return result;
    scroll->position += ((View *)mobLayout)->owner->speed;
    length = Text_Parse((const char *)TASK_TEXT, scroll->width, scroll->height, -1, -1, 0, 0, 0, 0, &length, 10);
    text = TASK_TEXT;
    buf = TextBuf_Reserve(length + 1);
    buf = Text_Expand(text, buf, length + 1);
    Text_Parse(buf, scroll->width, scroll->height, -1, -1, 0, 0, scroll->charDelay, &endTime, 0, 10);
    endTime = (endTime + scroll->fadeSpan) << 8;
    if (scroll->position >= endTime)
        scroll->position = -1;
#ifdef CCC_PORT
    if (scroll->position == -1)
        Reading_EndText();
#endif
    return result;
}
