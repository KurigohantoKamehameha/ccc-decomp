#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" {
int DialogBox_GetTextLayer(void);
int DialogBox_GetFrameLayer();
void Mob_Draw(MobLayout *, int, float, float);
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
    Mob_Draw(l, 0, 0.0f, 0.0f);
    return r;
}
}
