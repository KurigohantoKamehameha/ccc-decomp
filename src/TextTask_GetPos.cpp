#include "game/render_task.h"
#include "game/text_scroll.h"

extern "C" int TextTask_GetPos(RenderTask *p0)
{
    if (!(((TextScroll *)p0->param) != 0)) {
        return -1;
    }
    return ((TextScroll *)p0->param)->position;
}
