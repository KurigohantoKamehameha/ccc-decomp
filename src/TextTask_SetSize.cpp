#include "game/render_task.h"
#include "game/text_scroll.h"

extern "C" void TextTask_SetSize(struct RenderTask *s, int a, int b)
{
    struct TextScroll *u = ((struct TextScroll *)s->param);
    if (u) {
        u->width = a;
        u->height = b;
    }
}
