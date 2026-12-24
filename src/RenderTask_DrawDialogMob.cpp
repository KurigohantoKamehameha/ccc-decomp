#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/mob_funcs.h"
#include "game/dialog_box_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
#define MAX(a, b) ((a) < (b) ? (b) : (a))

int RenderTask_DrawDialogMob(void *o, RenderTask *renderTask)
{
    MobLayout *l = (MobLayout *)renderTask->data;
    int r = 1;
    int i;
    int w;
    int a, b;
    if (renderTask->frame == -1)
        return r;
    w = 0;
    a = DialogBox_GetTextLayer();
    b = DialogBox_GetFrameLayer();
    if (a > 0)
        w = MAX(w, a);
    if (b > 0)
        w = MAX(w, b);
    l->layer = w;
    for (i = 0; i < l->count; i++)
        ((RenderTask *)l->parts)[i].priority = 8;
    Mob_Draw((Script *)l, 0.0f, 0.0f, 0);
    return r;
}
}
