#include "game/render_task_funcs.h"

extern "C" void Layout_DrawFrame(void *, void *, int, int, float, float);

void RenderTask_DrawLayout(void *a, void *b)
{
    Layout_DrawFrame(a, b, 0, 0, 0.0f, 0.0f);
}
