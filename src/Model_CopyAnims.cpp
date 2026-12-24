#include "game/model.h"

extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" void Model_CopyAnims(Model *d, Model *s)
{
    memcpy(d->motions, s->motions, 0x80);
    d->motionCount = s->motionCount;
    d->uvAnim = s->uvAnim;
    d->colorAnim = s->colorAnim;
    d->materialAnim = s->materialAnim;
}
