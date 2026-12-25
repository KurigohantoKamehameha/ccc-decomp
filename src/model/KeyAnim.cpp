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

int KeyAnim_GetKey(int p0, int p1, int p2)
{
    return (p0 + ((p1 & 0xFF) * p2));
}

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

void KeyAnim_GetSplineKeys(int param_1, unsigned int param_2, unsigned char param_3, unsigned int *param_4,
    unsigned int *param_5, unsigned int *param_6, unsigned int *param_7)
{
    unsigned int uVar1;

    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) - 1);
    *param_4 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5));
    *param_5 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) + 1);
    *param_6 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) + 2);
    *param_7 = uVar1;
    if (*(unsigned short *)*param_5 == 0) {
        *param_4 = (unsigned int)((unsigned short *)*param_5);
    }
    if (*(unsigned short *)*param_6 == 0x4000) {
        uVar1 = *param_5;
        *param_6 = uVar1;
        *param_7 = uVar1;
        return;
    }
    if (*(unsigned short *)*param_7 == 0x4000) {
        *param_7 = (unsigned int)((unsigned short *)*param_6);
    }
}

FloatKey *KeyAnim_Advance(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & 1) && !(keyAnim->flags & 0x10) && keyAnim->time < 16384.0f) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key + 1);
        float t;
        if (!(keyAnim->time < (float)key->frame)) {
            if (key->jump >= 0 && key->tag == 0 && key->tag == g_EffectTag) {
                struct FloatKey *k2 = (FloatKey *)KeyAnim_GetKey((int)p1, p2, key->jump);
                keyAnim->time = (float)k2->frame;
                t = keyAnim->time + dt;
                keyAnim->key = key->jump;
            } else {
                t = keyAnim->time + dt;
                keyAnim->key++;
            }
            keyAnim->flags |= 2;
        } else {
            t = keyAnim->time + dt;
            keyAnim->flags &= ~2;
            if (key->frame == 0x4000) {
                keyAnim->flags |= 0x10;
            }
        }
        keyAnim->time = t;
        ret = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key);
    }
    return ret;
}

FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt)
{
    struct FloatKey *ret = 0;
    if ((keyAnim->flags & 1) && !(keyAnim->flags & 0x10) && keyAnim->time < 16384.0f) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key + 1);
        if (!(keyAnim->time < (float)key->frame)) {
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
            if (key->frame == 0x4000) {
                keyAnim->flags |= 0x10;
            }
        }
        keyAnim->time += dt;
        ret = (FloatKey *)KeyAnim_GetKey((int)p1, p2, keyAnim->key);
    }
    return ret;
}

int KeyAnim_IsActive(KeyAnim *keyAnim)
{
    return (keyAnim->flags & 0x1);
}

int KeyAnim_IsFlag2(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x2) >> 1);
}

int KeyAnim_IsFlag4(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x4) >> 2);
}

int KeyAnim_IsConstant(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x10) >> 4);
}
