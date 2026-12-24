#include "game/actor.h"

typedef struct {
    char pad[0x145];
    unsigned char clearMask;
    char gap[0x6E];
    float time;
} Anim;

typedef struct {
    int f0;
    int id;
} Request;

extern unsigned int D_089BE5A8;
extern void *CharaAnimPaks_Find(void *owner, int id);
extern void MaterialAnim_ClearFlag(void *motion, unsigned int mask);
extern void MaterialAnim_SetFlag(void *motion, unsigned int mask);
extern void Model_SetMaterialAnim(Anim *anim, void *motion);
extern void Model_ClearMaterialAnim(Anim *anim);

void Chara_SetMaterialAnimById(Actor *owner, Anim *anim, Request *request)
{
    void *motion;
    unsigned int mask;
    unsigned char clearMask;

    if (!owner || !anim || !request) {
        return;
    }
    motion = CharaAnimPaks_Find( (char *)owner->animPaks, request->id);
    if (motion) {
        clearMask = anim->clearMask != 0;
        mask = D_089BE5A8;
        if (clearMask & 0xFF) {
            MaterialAnim_ClearFlag(motion, mask);
        } else {
            MaterialAnim_SetFlag(motion, mask);
        }
        Model_SetMaterialAnim(anim, motion);
        anim->time = 0.0f;
    } else {
        Model_ClearMaterialAnim(anim);
    }
}
