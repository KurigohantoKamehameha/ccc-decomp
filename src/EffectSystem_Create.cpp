#include "game/effect.h"

extern "C" int EffectName_FromId(int);
extern "C" Effect *EffectSystem_CreateByName(int, int);

extern "C" Effect *EffectSystem_Create(int p0, int p1)
{
    int r0 = EffectName_FromId(p0);
    Effect *r1 = EffectSystem_CreateByName(r0, p1);
    if (r1 != 0) {
        r1->key = p0;
        return r1;
    }
    return r1;
}
