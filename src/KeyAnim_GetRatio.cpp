#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

extern "C" {
float KeyAnim_GetRatio(KeyAnim *keyAnim, void *p1, unsigned char p2)
{
    struct AnimKey *k0 = (AnimKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key);
    struct AnimKey *k1 = (AnimKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key + 1);
    float r = 0.0f;
    if (k1->frame != 0x4000) {
        float span = (float)(k1->frame - k0->frame);
        float dt = keyAnim->time - (float)k0->frame;
        float inv = 1.0f / span;
        if (dt != 0.0f) {
            switch (k0->curve & 0xF) {
            case 1: {
                float half = span * 0.5f;
                float inv2 = inv * 2.0f;
                if (dt <= half) {
                    float t = dt * inv2;
                    r = t * t * t * t * 0.5f;
                } else {
                    float t = 1.0f - (dt - half) * inv2;
                    r = 1.0f - t * t * t * t * 0.5f;
                }
                break;
            }
            case 2: {
                float t = dt * inv;
                r = t * t;
                break;
            }
            case 3: {
                float t = 1.0f - dt * inv;
                r = 1.0f - t * t;
                break;
            }
            default:
                r = dt * inv;
                break;
            }
            if (r < 0.0f)
                r = 0.0f;
            if (!(r <= 1.0f))
                r = 1.0f;
        }
    }
    return r;
}
}
