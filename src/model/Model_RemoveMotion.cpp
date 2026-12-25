#include "game/model.h"
#include "game/model_funcs.h"

extern "C" void Model_RemoveMotion(Model *model, Motion *v)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (model->motions[i] == v) {
            model->motions[i] = 0;
            if (model->motion == v)
                model->motion = 0;
            model->motionCount--;
            return;
        }
    }
}
