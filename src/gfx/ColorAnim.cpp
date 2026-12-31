#include "game/ref.h"
#include "game/addr.h"
#include "game/color_anim.h"
#include "game/anim_timing.h"
#include "game/color.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

ColorAnim *ColorAnim_Ctor(ColorAnim *colorAnim)
{
    colorAnim->data = 0;
    return colorAnim;
}

void ColorAnim_Dtor(ColorAnim *colorAnim, int flag)
{
    if (colorAnim) {
        ColorAnim_Unload(colorAnim);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), colorAnim);
    }
}

void ColorAnim_Unload(ColorAnim *colorAnim)
{
    if (colorAnim->data) {
        File_Free(colorAnim->data);
        colorAnim->data = 0;
    }
}

void ColorAnim_Load(ColorAnim *colorAnim, char *src)
{
    colorAnim->data = File_Load(src, 0, 0, -1, 0, 0);
    ColorAnim_Relocate(colorAnim);
}

void ColorAnim_LoadAtHeapEnd(ColorAnim *colorAnim, char *src)
{
    colorAnim->data = File_Load(src, FILE_AT_HEAP_END, 0, -1, 0, 0);
    ColorAnim_Relocate(colorAnim);
}

float ColorAnim_GetLength(ColorAnim *colorAnim)
{
    AnimTiming *animTiming = ((AnimTiming *)colorAnim->data);
    if (!animTiming)
        return 0.0f;
    return (animTiming->frameCount - 1.0f) * animTiming->frameTime;
}

void *ColorAnim_FindKeys(ColorAnim *colorAnim, int id, void *prev, void *next, float t)
{
    ColorAnimData *anim = (ColorAnimData *)colorAnim->data;
    ColorAnimTrack *track = 0;
    float rate = anim->rate;
    ColorAnimKey *key;
    int i;
    for (i = 0; i < anim->trackCount; i++) {
        if (anim->tracks[i].id == id) {
            track = &anim->tracks[i];
            break;
        }
    }
    if (track == 0)
        return 0;
    key = track->keys;
    for (i = 0; i < track->keyCount; i++, key++) {
        if (!(rate * key->frame < t)) {
            if (i != 0) {
                *((ColorAnimKey **)prev) = key - 1;
                *((ColorAnimKey **)next) = key;
            } else {
                *((ColorAnimKey **)next) = key;
                *((ColorAnimKey **)prev) = key;
            }
            return track;
        }
    }
    return track;
}

void ColorAnim_Relocate(ColorAnim *colorAnim)
{
    if (!(((AnimTiming *)colorAnim->data)->flags & ANIM_TIMING_RELOCATED)) {
        ColorAnimTrack *entry;
        int i;
        Addr tracks = 0;
        if (((AnimTiming *)colorAnim->data)->tracks)
            tracks = (Addr)((AnimTiming *)colorAnim->data)->tracks + (Addr) & ((AnimTiming *)colorAnim->data)->tracks;
        ((AnimTiming *)colorAnim->data)->tracks = (void *)tracks;
        entry = (ColorAnimTrack *)((AnimTiming *)colorAnim->data)->tracks;
        for (i = 0; i < ((AnimTiming *)colorAnim->data)->trackCount; i++) {
            Addr keys = 0;
            if (entry[i].keys)
                keys = (Addr)entry[i].keys + (Addr)&entry[i].keys;
            entry[i].keys = (ColorAnimKey *)keys;
        }
        ((AnimTiming *)colorAnim->data)->flags |= ANIM_TIMING_RELOCATED;
    }
}

static inline float Clamp(float x)
{
    return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x;
}

void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *keys)
{
    float r, g, b, a;
    ColorKey *key;
    KeyAnim_Clear((KeyAnim *)colorKeyAnim);
    r = ColorKeys_GetRandomR((char *)keys);
    g = ColorKeys_GetRandomG(keys);
    b = ColorKeys_GetRandomB((char *)keys);
    a = ColorKeys_GetRandomA(keys);
    r = Clamp(r);
    g = Clamp(g);
    b = Clamp(b);
    a = Clamp(a);
    if (keys) {
        key = (ColorKey *)KeyAnim_GetKey((Addr)keys, 0x10, 0);
        if (ColorKeys_GetRandomR((char *)keys) != 0.0f || ColorKeys_GetRandomG(keys) != 0.0f ||
            ColorKeys_GetRandomB((char *)keys) != 0.0f || ColorKeys_GetRandomA(keys) != 0.0f) {
            if (ColorKeys_GetRandomR((char *)keys) != 0.0f && ColorKeys_GetRandomG(keys) < 0.0f &&
                ColorKeys_GetRandomB((char *)keys) < 0.0f) {
                colorKeyAnim->r = colorKeyAnim->g = colorKeyAnim->b = 1.0f - Random_FloatHalf() * r;
            } else {
                colorKeyAnim->r = 1.0f - Random_FloatHalf() * r;
                colorKeyAnim->g = 1.0f - Random_FloatHalf() * g;
                colorKeyAnim->b = 1.0f - Random_FloatHalf() * b;
            }
            colorKeyAnim->a = 1.0f - Random_FloatHalf() * a;
            colorKeyAnim->flags |= KEY_ANIM_RANDOM;
        } else {
            colorKeyAnim->r = colorKeyAnim->g = colorKeyAnim->b = colorKeyAnim->a = 1.0f;
        }
        colorKeyAnim->red = key->r;
        colorKeyAnim->green = key->g;
        colorKeyAnim->blue = key->b;
        colorKeyAnim->alpha = key->a;
        KeyAnim_CheckKeys((KeyAnim *)colorKeyAnim, (Addr)keys, 0x10);
    }
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline unsigned char ToByte(float v)
{
    return v < 0.0f ? 0 : (v > 255.0f ? 255 : (int)v);
}

static inline void SetColor(ColorKeyAnim *object, float r, float g, float b, float a)
{
    object->red = ToByte(r);
    object->green = ToByte(g);
    object->blue = ToByte(b);
    object->alpha = ToByte(a);
}

void ColorAnim_Update(void *anim, Addr frame)
{
    ColorKey *key = (ColorKey *)KeyAnim_Advance((KeyAnim *)anim, (void *)frame, 0x10, g_ParticleStep);
    float ratio;
    unsigned char r, g, b, a;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)anim, (void *)frame, 0x10);
    if (ratio == 0.0f)
        return;
    ((ColorKeyAnim *)anim)->red = (int)Lerp(key[0].r, key[1].r, ratio);
    ((ColorKeyAnim *)anim)->green = (int)Lerp(key[0].g, key[1].g, ratio);
    ((ColorKeyAnim *)anim)->blue = (int)Lerp(key[0].b, key[1].b, ratio);
    ((ColorKeyAnim *)anim)->alpha = (int)Lerp(key[0].a, key[1].a, ratio);
    r = ((ColorKeyAnim *)anim)->red;
    g = ((ColorKeyAnim *)anim)->green;
    b = ((ColorKeyAnim *)anim)->blue;
    a = ((ColorKeyAnim *)anim)->alpha;
    SetColor((ColorKeyAnim *)anim, r, g, b, a);
}

struct Vec4View : Vec4 {
    float &operator[](int i) { return (&x)[i]; }
};

extern Rgba g_ColorAnimResult;

Rgba ColorAnim_GetColor(void *animPtr, Vec4View *scale)
{
    ColorKeyAnim *anim = (ColorKeyAnim *)animPtr;
    Vec4View color;
    if (scale) {
        color[0] = anim->red * anim->r * (*scale)[0];
        color[1] = anim->green * anim->g * (*scale)[1];
        color[2] = anim->blue * anim->b * (*scale)[2];
        color[3] = anim->alpha * anim->a * (*scale)[3];
    } else {
        color[0] = anim->red * anim->r;
        color[1] = anim->green * anim->g;
        color[2] = anim->blue * anim->b;
        color[3] = anim->alpha * anim->a;
    }
    color[0] = color[0] >= 0.0f ? (color[0] <= 255.0f ? color[0] : 255.0f) : 0.0f;
    color[1] = color[1] >= 0.0f ? (color[1] <= 255.0f ? color[1] : 255.0f) : 0.0f;
    color[2] = color[2] >= 0.0f ? (color[2] <= 255.0f ? color[2] : 255.0f) : 0.0f;
    color[3] = color[3] >= 0.0f ? (color[3] <= 255.0f ? color[3] : 255.0f) : 0.0f;
    g_ColorAnimResult.r = (int)color[0];
    g_ColorAnimResult.g = (int)color[1];
    g_ColorAnimResult.b = (int)color[2];
    g_ColorAnimResult.a = (int)color[3];
    return g_ColorAnimResult;
}

void ColorAnim_WriteColor(ColorAnim *colorAnim, int id, unsigned int *dst, float time)
{
    float rgba[4];
    ColorAnimKey *k0;
    ColorAnimKey *k1;
    float step;
    ColorAnimTrack *track;
    float ratio;
    float zero = 0.0f;
    step = ((AnimTiming *)colorAnim->data)->frameTime;
    rgba[0] = zero;
    rgba[1] = zero;
    rgba[2] = zero;
    rgba[3] = zero;
    k0 = 0;
    k1 = 0;
    track = (ColorAnimTrack *)ColorAnim_FindKeys(colorAnim, id, &k0, &k1, time);
    if (!track || !k0 || !k1) {
        return;
    }
    ratio = Vfpu_Fabsf((float)k1->frame * step - time - step);
    if (ratio != 0.0f) {
        ratio /= step;
    }
    if (track->hasColor) {
        if (k0->r != k1->r) {
            Math_Lerp(&rgba[1], k0->r, k1->r, ratio);
        } else {
            rgba[1] = k0->r;
        }
        if (k0->g != k1->g) {
            Math_Lerp(&rgba[2], k0->g, k1->g, ratio);
        } else {
            rgba[2] = k0->g;
        }
        if (k0->b != k1->b) {
            Math_Lerp(&rgba[3], k0->b, k1->b, ratio);
        } else {
            rgba[3] = k0->b;
        }
    } else {
        rgba[1] = (float)(*dst & 0xFFU) / 255.0f;
        rgba[2] = (float)((*dst & 0xFF00U) >> 8) / 255.0f;
        rgba[3] = (float)((*dst & 0xFF0000U) >> 16) / 255.0f;
    }
    if (track->hasAlpha) {
        if (k0->a != k1->a) {
            Math_Lerp(&rgba[0], k0->a, k1->a, ratio);
        } else {
            rgba[0] = k0->a;
        }
        rgba[0] = 1.0f - rgba[0];
    } else {
        rgba[0] = (float)((*dst & 0xFF000000U) >> 24) / 255.0f;
    }
    if (dst) {
        *dst = (((unsigned int)(unsigned char)(int)(rgba[0] * 255.0f) & 0xFF) << 24) |
               (((unsigned int)(unsigned char)(int)(rgba[3] * 255.0f) & 0xFF) << 16) |
               (((unsigned int)(unsigned char)(int)(rgba[2] * 255.0f) & 0xFF) << 8) |
               ((unsigned int)(unsigned char)(int)(rgba[1] * 255.0f) & 0xFF);
    }
}
