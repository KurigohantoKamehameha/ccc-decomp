#include "game/funcs.h"
struct Model;
extern "C" void Model_Unload(void *);

extern "C" void Model_Dtor(Model *model, int flag)
{
    if (model) {
        Model_Unload(model);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), model);
    }
}
