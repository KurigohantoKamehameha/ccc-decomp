#include "game/model.h"
#include "game/model_funcs.h"

struct S {
    int a;
    int modelData;
};

void Model_InitFrom(Model *t, Model *sArg, unsigned int fl, unsigned char b)
{
    S *s = (S *)sArg;
    t->tagged8 = 1;
    t->data = (void *)(s->modelData);
    t->flags |= fl;
    Model_CreateInstanceData(t, b);
}
