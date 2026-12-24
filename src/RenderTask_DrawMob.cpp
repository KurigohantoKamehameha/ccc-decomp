#include "game/vec.h"
#include "game/render_task.h"
extern "C" {

typedef unsigned char u8;
void Mob_Draw(int a, int b, float x, float y);

int RenderTask_DrawMob(int a, RenderTask *renderTask)
{
    int r = 1;
    unsigned long new_var;
    new_var = ((int)renderTask->data);
    if (renderTask->frame != (-1)) {
        if (1) {
            Mob_Draw(new_var, 0, 0.0f, 0.0f);
        }
    }
    return r;
}
}
