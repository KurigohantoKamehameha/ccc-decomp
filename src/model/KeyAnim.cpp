#include "game/addr.h"
#include "game/key_anim.h"
#include "game/effect_globals.h"
#include "game/key_anim_funcs.h"
#include "game/value_anims.h"

void KeyAnim_Clear(KeyAnim *keyAnim)
{
    keyAnim->flags = 0;
    keyAnim->time = 0.0f;
    keyAnim->key = 0;
}

int KeyAnim_GetKey(int keys, int stride, int index)
{
    return (keys + ((stride & 0xFF) * index));
}

float KeyAnim_GetRatio(KeyAnim *keyAnim, void *keys, unsigned char stride)
{
    struct AnimKey *k0 = (AnimKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key);
    struct AnimKey *k1 = (AnimKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key + 1);
    float ratio = 0.0f;
    if (k1->frame != KEY_FRAME_END) {
        float span = (float)(k1->frame - k0->frame);
        float dt = keyAnim->time - (float)k0->frame;
        float inv = 1.0f / span;
        if (dt != 0.0f) {
            switch (k0->curve & KEY_CURVE_EASE_MASK) {
            case KEY_CURVE_EASE_IN_OUT: {
                float half = span * 0.5f;
                float inv2 = inv * 2.0f;
                if (dt <= half) {
                    float t = dt * inv2;
                    ratio = t * t * t * t * 0.5f;
                } else {
                    float t = 1.0f - (dt - half) * inv2;
                    ratio = 1.0f - t * t * t * t * 0.5f;
                }
                break;
            }
            case KEY_CURVE_EASE_IN: {
                float t = dt * inv;
                ratio = t * t;
                break;
            }
            case KEY_CURVE_EASE_OUT: {
                float t = 1.0f - dt * inv;
                ratio = 1.0f - t * t;
                break;
            }
            default:
                ratio = dt * inv;
                break;
            }
            if (ratio < 0.0f)
                ratio = 0.0f;
            if (!(ratio <= 1.0f))
                ratio = 1.0f;
        }
    }
    return ratio;
}

void KeyAnim_GetSplineKeys(int keyAnim, unsigned int keys, unsigned char stride, unsigned int *out0, unsigned int *out1,
    unsigned int *out2, unsigned int *out3)
{
    unsigned int uVar1;

    uVar1 = KeyAnim_GetKey(keys, stride, ((KeyAnim *)keyAnim)->key - 1);
    *out0 = uVar1;
    uVar1 = KeyAnim_GetKey(keys, stride, ((KeyAnim *)keyAnim)->key);
    *out1 = uVar1;
    uVar1 = KeyAnim_GetKey(keys, stride, ((KeyAnim *)keyAnim)->key + 1);
    *out2 = uVar1;
    uVar1 = KeyAnim_GetKey(keys, stride, ((KeyAnim *)keyAnim)->key + 2);
    *out3 = uVar1;
    if (*(unsigned short *)*out1 == 0) {
        *out0 = (UAddr)((unsigned short *)*out1);
    }
    if (*(unsigned short *)*out2 == KEY_FRAME_END) {
        uVar1 = *out1;
        *out2 = uVar1;
        *out3 = uVar1;
        return;
    }
    if (*(unsigned short *)*out3 == KEY_FRAME_END) {
        *out3 = (UAddr)((unsigned short *)*out2);
    }
}

FloatKey *KeyAnim_Advance(KeyAnim *keyAnim, void *keys, unsigned char stride, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & KEY_ANIM_ACTIVE) && !(keyAnim->flags & KEY_ANIM_CONSTANT) && keyAnim->time < 16384.0f) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key + 1);
        float t;
        if (!(keyAnim->time < (float)key->frame)) {
            if (key->jump >= 0 && key->tag == 0 && key->tag == g_EffectTag) {
                struct FloatKey *k2 = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, key->jump);
                keyAnim->time = (float)k2->frame;
                t = keyAnim->time + dt;
                keyAnim->key = key->jump;
            } else {
                t = keyAnim->time + dt;
                keyAnim->key++;
            }
            keyAnim->flags |= KEY_ANIM_NEW_KEY;
        } else {
            t = keyAnim->time + dt;
            keyAnim->flags &= ~KEY_ANIM_NEW_KEY;
            if (key->frame == KEY_FRAME_END) {
                keyAnim->flags |= KEY_ANIM_CONSTANT;
            }
        }
        keyAnim->time = t;
        ret = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key);
    }
    return ret;
}

FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *keys, unsigned char stride, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & KEY_ANIM_ACTIVE) && !(keyAnim->flags & KEY_ANIM_CONSTANT) && keyAnim->time < 16384.0f) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key + 1);
        if (!(keyAnim->time < (float)key->frame)) {
            struct FloatKey *kcur = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key);
            if (kcur->jump >= 0 && kcur->tag == 0 && kcur->tag == g_EffectTag) {
                struct FloatKey *k2 = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, kcur->jump);
                keyAnim->time = (float)k2->frame;
                keyAnim->key = kcur->jump;
            } else {
                keyAnim->key++;
            }
            keyAnim->flags |= KEY_ANIM_NEW_KEY;
        } else {
            keyAnim->flags &= ~KEY_ANIM_NEW_KEY;
            if (key->frame == KEY_FRAME_END) {
                keyAnim->flags |= KEY_ANIM_CONSTANT;
            }
        }
        keyAnim->time += dt;
        ret = (FloatKey *)KeyAnim_GetKey((Addr)keys, stride, keyAnim->key);
    }
    return ret;
}

int KeyAnim_IsActive(KeyAnim *keyAnim)
{
    return (keyAnim->flags & KEY_ANIM_ACTIVE);
}

int KeyAnim_IsNewKey(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & KEY_ANIM_NEW_KEY) >> 1);
}

int KeyAnim_IsFlag4(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & KEY_ANIM_OPTION) >> 2);
}

int KeyAnim_IsConstant(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & KEY_ANIM_CONSTANT) >> 4);
}

void KeyAnim_CheckKeys(KeyAnim *keyAnim, int keys, unsigned char stride)
{
    if (*(unsigned short *)KeyAnim_GetKey(keys, stride, 1) != KEY_FRAME_END)
        keyAnim->flags |= KEY_ANIM_ACTIVE;
    else
        keyAnim->flags |= KEY_ANIM_CONSTANT;
}
