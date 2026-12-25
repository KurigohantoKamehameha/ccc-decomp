#include "game/color_anim.h"
#include "game/anim_timing.h"
#include "game/color.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"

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
            Heap_FreeOrFail(Heap_Get(3), colorAnim);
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

void ColorAnim_LoadMode4(ColorAnim *colorAnim, char *src)
{
    colorAnim->data = File_Load(src, 4, 0, -1, 0, 0);
    ColorAnim_Relocate(colorAnim);
}

float ColorAnim_GetLength(ColorAnim *colorAnim)
{
    AnimTiming *animTiming = ((AnimTiming *)colorAnim->data);
    if (!animTiming)
        return 0.0f;
    return (animTiming->frameCount - 1.0f) * animTiming->frameTime;
}

typedef struct Key {
    int t;
    int pad[4];
} Key;

typedef struct ColorAnimTrack {
    char pad[0x20];
    int id;
    int n;
    int pad2;
    Key *keys;
} ColorAnimTrack;

typedef struct Anim {
    int pad;
    float rate;
    int n;
    ColorAnimTrack *tracks;
} Anim;

void *ColorAnim_FindKeys(ColorAnim *colorAnim, int id, void *prev, void *next, float t)
{
    Anim *anim = (Anim *)colorAnim->data;
    ColorAnimTrack *track = 0;
    float rate = anim->rate;
    Key *key;
    int i;
    for (i = 0; i < anim->n; i++) {
        if (anim->tracks[i].id == id) {
            track = &anim->tracks[i];
            break;
        }
    }
    if (track == 0)
        return 0;
    key = track->keys;
    for (i = 0; i < track->n; i++, key++) {
        if (!(rate * key->t < t)) {
            if (i != 0) {
                *((Key **)prev) = key - 1;
                *((Key **)next) = key;
            } else {
                *((Key **)next) = key;
                *((Key **)prev) = key;
            }
            return track;
        }
    }
    return track;
}

void ColorAnim_Relocate(ColorAnim *colorAnim)
{
    if (!(((AnimTiming *)colorAnim->data)->flags & 1)) {
        ColorAnimTrack *entry;
        int i;
        int tracks = 0;
        if (((AnimTiming *)colorAnim->data)->tracks)
            tracks = (int)((AnimTiming *)colorAnim->data)->tracks + (int)&((AnimTiming *)colorAnim->data)->tracks;
        ((AnimTiming *)colorAnim->data)->tracks = (void *)tracks;
        entry = (ColorAnimTrack *)((AnimTiming *)colorAnim->data)->tracks;
        for (i = 0; i < ((AnimTiming *)colorAnim->data)->trackCount; i++) {
            int keys = 0;
            if (entry[i].keys)
                keys = (int)entry[i].keys + (int)&entry[i].keys;
            entry[i].keys = (Key *)keys;
        }
        ((AnimTiming *)colorAnim->data)->flags |= 1;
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
        key = (ColorKey *)KeyAnim_GetKey((int)keys, 0x10, 0);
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
            colorKeyAnim->flags |= 8;
        } else {
            colorKeyAnim->r = colorKeyAnim->g = colorKeyAnim->b = colorKeyAnim->a = 1.0f;
        }
        colorKeyAnim->red = key->r;
        colorKeyAnim->green = key->g;
        colorKeyAnim->blue = key->b;
        colorKeyAnim->alpha = key->a;
        KeyAnim_CheckKeys((KeyAnim *)colorKeyAnim, (int)keys, 0x10);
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

void ColorAnim_Update(void *anim, int frame)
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

extern Rgba D_08AEFEE0;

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
    D_08AEFEE0.r = (int)color[0];
    D_08AEFEE0.g = (int)color[1];
    D_08AEFEE0.b = (int)color[2];
    D_08AEFEE0.a = (int)color[3];
    return D_08AEFEE0;
}
