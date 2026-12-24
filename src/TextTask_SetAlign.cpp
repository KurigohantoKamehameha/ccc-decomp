#include "game/render_task.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"

void TextTask_SetAlign(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->align = p1;
    } else {
    }
    return;
}
