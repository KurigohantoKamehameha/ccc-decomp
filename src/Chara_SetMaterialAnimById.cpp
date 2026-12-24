#include "game/actor.h"
#include "game/material_anim.h"
#include "game/chara_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/chara_anim_paks_globals.h"

extern "C" {
typedef struct MaterialAnimRequest
{
    int f0;
    int id;
} MaterialAnimRequest;

extern MaterialAnim *CharaAnimPaks_Find(CharaAnimPaks *, int);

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
        mask = (unsigned int)D_089BE5A8;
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
