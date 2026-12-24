#include "game/render_task.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"

void TextTask_SetSize(RenderTask *renderTask, int a, int b)
{
    struct TextScroll *u = ((struct TextScroll *)renderTask->param);
    if (u) {
        u->width = a;
        u->height = b;
    }
}
