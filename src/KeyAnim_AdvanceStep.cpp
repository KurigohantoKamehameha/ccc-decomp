#include "game/key_anim.h"
#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/effect_globals.h"

extern "C" {

FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & 1) && !(keyAnim->flags & 0x10) && keyAnim->time < 16384.0f) {
        struct FloatKey *k = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key + 1);
        if (!(keyAnim->time < (float)k->frame)) {
            struct FloatKey *kcur = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key);
            if (kcur->jump >= 0 && kcur->tag == 0 && kcur->tag == g_EffectTag) {
                struct FloatKey *k2 = (FloatKey *)KeyAnim_GetKey((int)p1, p2, kcur->jump);
                keyAnim->time = (float)k2->frame;
                keyAnim->key = kcur->jump;
            } else {
                keyAnim->key++;
            }
            keyAnim->flags |= 2;
        } else {
            keyAnim->flags &= ~2;
            if (k->frame == 0x4000) {
                keyAnim->flags |= 0x10;
            }
        }
        keyAnim->time += dt;
        ret = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key);
    }
    return ret;
}
}
