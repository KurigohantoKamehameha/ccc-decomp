#include "game/render_task.h"
#include "game/text_scroll.h"

extern "C" void TextTask_SetFadeSpan(RenderTask *renderTask, int p1)
{
    if (((TextScroll *)renderTask->param) != 0) {
        ((TextScroll *)renderTask->param)->fadeSpan = p1;
    } else {
    }
    return;
}
