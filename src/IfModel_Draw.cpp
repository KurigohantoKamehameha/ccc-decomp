#include "game/if_model.h"

struct B {
    int x;
    void *p;
};

extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void IfModel_Draw(struct IfModel *model)
{
    if (model->state == 10)
        Mob_Draw(((struct B *)model->mob)->p, 0.0f, 0.0f, 0);
}
