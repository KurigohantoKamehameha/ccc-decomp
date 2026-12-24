#include "game/key_anim.h"
#include "game/value_anims.h"

extern "C" {
extern int g_EffectTag;
struct FloatKey *KeyAnim_GetKey(void *, unsigned char, int);

FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & 1) && !(keyAnim->flags & 0x10) && keyAnim->time < 16384.0f) {
        struct FloatKey *k = KeyAnim_GetKey(p1, p2, keyAnim->key + 1);
        if (!(keyAnim->time < (float)k->frame)) {
            struct FloatKey *kcur = KeyAnim_GetKey(p1, p2, keyAnim->key);
            if (kcur->jump >= 0 && kcur->tag == 0 && kcur->tag == g_EffectTag) {
                struct FloatKey *k2 = KeyAnim_GetKey(p1, p2, kcur->jump);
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
        ret = KeyAnim_GetKey(p1, p2, keyAnim->key);
    }
    return ret;
}
}
