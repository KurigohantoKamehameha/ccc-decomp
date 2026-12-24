#include "game/render_task.h"
#include "game/text_scroll.h"

extern "C" int TextTask_GetPos(RenderTask *renderTask)
{
    if (!(((TextScroll *)renderTask->param) != 0)) {
        return -1;
    }
    return ((TextScroll *)renderTask->param)->position;
}
