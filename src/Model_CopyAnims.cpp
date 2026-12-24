#include "game/model.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

void Model_CopyAnims(Model *d, Model *model2)
{
    memcpy(d->motions, model2->motions, 0x80);
    d->motionCount = model2->motionCount;
    d->uvAnim = model2->uvAnim;
    d->colorAnim = model2->colorAnim;
    d->materialAnim = model2->materialAnim;
}
