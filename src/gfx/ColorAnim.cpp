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

typedef struct Ent {
    char pad[0x2C];
    int off;
} Ent;

void ColorAnim_Relocate(ColorAnim *colorAnim)
{
    if (!(((AnimTiming *)colorAnim->data)->flags & 1)) {
        Ent *entry;
        int i;
        int tracks = 0;
        if (((AnimTiming *)colorAnim->data)->tracks)
            tracks = (int)((AnimTiming *)colorAnim->data)->tracks + (int)&((AnimTiming *)colorAnim->data)->tracks;
        ((AnimTiming *)colorAnim->data)->tracks = (void *)tracks;
        entry = (Ent *)((AnimTiming *)colorAnim->data)->tracks;
        for (i = 0; i < ((AnimTiming *)colorAnim->data)->trackCount; i++) {
            int keys = 0;
            if (entry[i].off)
                keys = entry[i].off + (int)&entry[i].off;
            entry[i].off = keys;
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

typedef struct Obj {
    char pad00[0x20];
    unsigned char r, g, b, a;
} Obj;

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline unsigned char ToByte(float v)
{
    return v < 0.0f ? 0 : (v > 255.0f ? 255 : (int)v);
}

static inline void SetColor(Obj *object, float r, float g, float b, float a)
{
    object->r = ToByte(r);
    object->g = ToByte(g);
    object->b = ToByte(b);
    object->a = ToByte(a);
}

void ColorAnim_Update(void *anim, int frame)
{
    ColorKey *key = (ColorKey *)KeyAnim_Advance((KeyAnim *)((Obj *)anim), (void *)frame, 0x10, g_ParticleStep);
    float ratio;
    unsigned char r, g, b, a;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((Obj *)anim), (void *)frame, 0x10);
    if (ratio == 0.0f)
        return;
    ((Obj *)anim)->r = (int)Lerp(key[0].r, key[1].r, ratio);
    ((Obj *)anim)->g = (int)Lerp(key[0].g, key[1].g, ratio);
    ((Obj *)anim)->b = (int)Lerp(key[0].b, key[1].b, ratio);
    ((Obj *)anim)->a = (int)Lerp(key[0].a, key[1].a, ratio);
    r = ((Obj *)anim)->r;
    g = ((Obj *)anim)->g;
    b = ((Obj *)anim)->b;
    a = ((Obj *)anim)->a;
    SetColor((Obj *)anim, r, g, b, a);
}

struct Vec4View : Vec4 {
    float &operator[](int i) { return (&x)[i]; }
};

extern Rgba D_08AEFEE0;

Rgba ColorAnim_GetColor(void *anim, Vec4View *scale)
{
    Vec4View color;
    if (scale) {
        color[0] = ((unsigned char *)anim)[0x20] * ((float *)anim)[4] * (*scale)[0];
        color[1] = ((unsigned char *)anim)[0x21] * ((float *)anim)[5] * (*scale)[1];
        color[2] = ((unsigned char *)anim)[0x22] * ((float *)anim)[6] * (*scale)[2];
        color[3] = ((unsigned char *)anim)[0x23] * ((float *)anim)[7] * (*scale)[3];
    } else {
        color[0] = ((unsigned char *)anim)[0x20] * ((float *)anim)[4];
        color[1] = ((unsigned char *)anim)[0x21] * ((float *)anim)[5];
        color[2] = ((unsigned char *)anim)[0x22] * ((float *)anim)[6];
        color[3] = ((unsigned char *)anim)[0x23] * ((float *)anim)[7];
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
