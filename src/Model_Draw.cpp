#include "game/model.h"
#include "game/model_funcs.h"

void Model_Draw(Model *t)
{
    if (t->flags & 0x20)
        Model_DrawSorted(t);
    else
        Model_DrawMeshes(t);
}
