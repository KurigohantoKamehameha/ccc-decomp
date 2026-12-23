#include "game/mob_layout.h"
#include "game/render_task.h"
typedef struct It { char p[0x10]; int state; char q[0x1E0 - 0x14]; } It;


int DialogBox_GetTextLayer(void);
int DialogBox_GetFrameLayer();
void Mob_Draw(MobLayout *, int, float, float);
#define MAX(a, b) ((a) < (b) ? (b) : (a))
int RenderTask_DrawDialogMob(void *o, RenderTask *e)
{
    MobLayout *l = e->text;
    int r = 1;
    int i; int w; int a, b;
    if (e->frame == -1) return r;
    w = 0;
    a = DialogBox_GetTextLayer();
    b = DialogBox_GetFrameLayer();
    if (a > 0) w = MAX(w, a);
    if (b > 0) w = MAX(w, b);
    l->layer = w;
    for (i = 0; i < l->count; i++) ((It *)l->parts)[i].state = 8;
    Mob_Draw(l, 0, 0.0f, 0.0f);
    return r;
}
