#include "game/field_obj.h"
#include "game/effect_pack.h"
extern "C" int EffectLists_GetCurrent();
extern "C" FieldObj *EffectList_New(int, int, int, EffectPack *, int);

extern "C" void *EffectLists_NewEffect(int p0, int p1, EffectPack *effectPack, int p3)
{
    int r0 = EffectLists_GetCurrent();
    FieldObj *r1 = EffectList_New(r0, p0, p1, effectPack, p3);
    if (r1 == 0) {
        return r1;
    }
    r1->attachActorId = -1;
    r1->attachBone = -1;
    effectPack->refCount = (effectPack->refCount + 1);
    return r1;
}
