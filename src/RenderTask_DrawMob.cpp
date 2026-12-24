#include "game/vec.h"
#include "game/render_task.h"
#include "game/mob_funcs.h"
#include "game/render_task_funcs.h"
#include "game/layout_funcs.h"
extern "C" {
typedef unsigned char u8;

int RenderTask_DrawMob(int a, RenderTask *renderTask)
{
    int r = 1;
    unsigned long new_var;
    new_var = ((int)renderTask->data);
    if (renderTask->frame != (-1)) {
        if (1) {
            Mob_Draw((Script *)new_var, 0.0f, 0.0f, 0);
        }
    }
    return r;
}
}
