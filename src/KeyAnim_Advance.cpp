#include "game/key_anim.h"
#include "game/value_anims.h"

extern "C" {
extern int g_EffectTag;
struct FloatKey *KeyAnim_GetKey(void *, unsigned char, int);

struct FloatKey *KeyAnim_Advance(struct KeyAnim *a, void *p1, unsigned char p2, float dt)
{
    struct FloatKey *ret = 0;
    if ((a->flags & 1) && !(a->flags & 0x10) && a->time < 16384.0f) {
        struct FloatKey *k = KeyAnim_GetKey(p1, p2, a->key + 1);
        float t;
        if (!(a->time < (float)k->frame)) {
            if (k->jump >= 0 && k->tag == 0 && k->tag == g_EffectTag) {
                struct FloatKey *k2 = KeyAnim_GetKey(p1, p2, k->jump);
                a->time = (float)k2->frame;
                t = a->time + dt;
                a->key = k->jump;
            } else {
                t = a->time + dt;
                a->key++;
            }
            a->flags |= 2;
        } else {
            t = a->time + dt;
            a->flags &= ~2;
            if (k->frame == 0x4000) {
                a->flags |= 0x10;
            }
        }
        a->time = t;
        ret = KeyAnim_GetKey(p1, p2, a->key);
    }
    return ret;
}
}
