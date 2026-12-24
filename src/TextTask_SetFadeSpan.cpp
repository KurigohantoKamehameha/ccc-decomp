#include "game/render_task.h"
#include "game/text_scroll.h"

extern "C" void TextTask_SetFadeSpan(RenderTask *p0, int p1)
{
    if (((TextScroll *)p0->param) != 0) {
        ((TextScroll *)p0->param)->fadeSpan = p1;
    } else {
    }
    return;
}
