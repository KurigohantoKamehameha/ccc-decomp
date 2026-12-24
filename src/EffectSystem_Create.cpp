#include "game/effect.h"
#include "game/effect_name_funcs.h"
#include "game/effect_system_funcs.h"

Effect *EffectSystem_Create(int p0, int p1)
{
    int r0 = (int)EffectName_FromId(p0);
    Effect *r1 = (Effect *)EffectSystem_CreateByName((void *)r0, p1);
    if (r1 != 0) {
        r1->key = p0;
        return r1;
    }
    return r1;
}
