#include "game/actor.h"
#include "game/material_anim.h"

extern "C" {
typedef struct MaterialAnimRequest
{
    int f0;
    int id;
} MaterialAnimRequest;

extern unsigned int D_089BE5A8;
extern MaterialAnim *CharaAnimPaks_Find(CharaAnimPaks *, int);
extern void MaterialAnim_ClearFlag(MaterialAnim *, unsigned int);
extern void MaterialAnim_SetFlag(MaterialAnim *, unsigned int);
extern void Model_SetMaterialAnim(Model *, MaterialAnim *);
extern void Model_ClearMaterialAnim(Model *);

void Chara_SetMaterialAnimById(Actor *owner, Model *model, void *request)
{
    MaterialAnim *anim;
    unsigned int mask;
    unsigned char loop;

    if (!owner || !model || !((MaterialAnimRequest *)request))
        return;
    anim = CharaAnimPaks_Find(&owner->animPaks, ((MaterialAnimRequest *)request)->id);
    if (anim) {
        loop = model->loop != 0;
        mask = D_089BE5A8;
        if (loop & 0xFF)
            MaterialAnim_ClearFlag(anim, mask);
        else
            MaterialAnim_SetFlag(anim, mask);
        Model_SetMaterialAnim(model, anim);
        model->materialTime = 0.0f;
    } else {
        Model_ClearMaterialAnim(model);
    }
}
}
