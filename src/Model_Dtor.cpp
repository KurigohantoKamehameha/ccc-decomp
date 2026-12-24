#include "game/heap_funcs.h"
#include "game/model_funcs.h"

void Model_Dtor(Model *model, int flag)
{
    if (model) {
        Model_Unload(model);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), model);
    }
}
