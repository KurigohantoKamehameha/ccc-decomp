#include "game/model.h"

extern "C" void Model_DrawSorted(Model *);
extern "C" void Model_DrawMeshes(Model *);

extern "C" void Model_Draw(Model *t)
{
    if (t->flags & 0x20)
        Model_DrawSorted(t);
    else
        Model_DrawMeshes(t);
}
