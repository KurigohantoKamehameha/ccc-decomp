#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

struct B {
    int x;
    void *p;
};

void IfModel_Draw(IfModel *model)
{
    if (model->state == 10)
        Mob_Draw((Script *)(((struct B *)model->mob)->p), 0.0f, 0.0f, 0);
}
