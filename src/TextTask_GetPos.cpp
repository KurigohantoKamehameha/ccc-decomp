#include "game/render_task.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"

int TextTask_GetPos(RenderTask *renderTask)
{
    if (!(((TextScroll *)renderTask->param) != 0)) {
        return -1;
    }
    return ((TextScroll *)renderTask->param)->position;
}
