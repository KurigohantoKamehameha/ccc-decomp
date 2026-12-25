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
    ColorAnimTrack *tr = 0;
    float rate = anim->rate;
    Key *key;
    int i;
    for (i = 0; i < anim->n; i++) {
        if (anim->tracks[i].id == id) {
            tr = &anim->tracks[i];
            break;
        }
    }
    if (tr == 0)
        return 0;
    key = tr->keys;
    for (i = 0; i < tr->n; i++, key++) {
        if (!(rate * key->t < t)) {
            if (i != 0) {
                *((Key **)prev) = key - 1;
                *((Key **)next) = key;
            } else {
                *((Key **)next) = key;
                *((Key **)prev) = key;
            }
            return tr;
        }
    }
    return tr;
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
        int p = 0;
        if (((AnimTiming *)colorAnim->data)->tracks)
            p = (int)((AnimTiming *)colorAnim->data)->tracks + (int)&((AnimTiming *)colorAnim->data)->tracks;
        ((AnimTiming *)colorAnim->data)->tracks = (void *)p;
        entry = (Ent *)((AnimTiming *)colorAnim->data)->tracks;
        for (i = 0; i < ((AnimTiming *)colorAnim->data)->trackCount; i++) {
            int q = 0;
            if (entry[i].off)
                q = entry[i].off + (int)&entry[i].off;
            entry[i].off = q;
        }
        ((AnimTiming *)colorAnim->data)->flags |= 1;
    }
}

static inline float Clamp(float x)
{
    return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x;
}

void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *t)
{
    float r, g, b, a;
    ColorKey *key;
    KeyAnim_Clear((KeyAnim *)colorKeyAnim);
    r = ColorKeys_GetRandomR((char *)t);
    g = ColorKeys_GetRandomG(t);
    b = ColorKeys_GetRandomB((char *)t);
    a = ColorKeys_GetRandomA(t);
    r = Clamp(r);
    g = Clamp(g);
    b = Clamp(b);
    a = Clamp(a);
    if (t) {
        key = (ColorKey *)KeyAnim_GetKey((int)t, 0x10, 0);
        if (ColorKeys_GetRandomR((char *)t) != 0.0f || ColorKeys_GetRandomG(t) != 0.0f ||
            ColorKeys_GetRandomB((char *)t) != 0.0f || ColorKeys_GetRandomA(t) != 0.0f) {
            if (ColorKeys_GetRandomR((char *)t) != 0.0f && ColorKeys_GetRandomG(t) < 0.0f &&
                ColorKeys_GetRandomB((char *)t) < 0.0f) {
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
        KeyAnim_CheckKeys((KeyAnim *)colorKeyAnim, (int)t, 0x10);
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

void ColorAnim_Update(void *s, int frame)
{
    ColorKey *key = (ColorKey *)KeyAnim_Advance((KeyAnim *)((Obj *)s), (void *)frame, 0x10, g_ParticleStep);
    float t;
    unsigned char r, g, b, a;
    if (!key)
        return;
    t = KeyAnim_GetRatio((KeyAnim *)((Obj *)s), (void *)frame, 0x10);
    if (t == 0.0f)
        return;
    ((Obj *)s)->r = (int)Lerp(key[0].r, key[1].r, t);
    ((Obj *)s)->g = (int)Lerp(key[0].g, key[1].g, t);
    ((Obj *)s)->b = (int)Lerp(key[0].b, key[1].b, t);
    ((Obj *)s)->a = (int)Lerp(key[0].a, key[1].a, t);
    r = ((Obj *)s)->r;
    g = ((Obj *)s)->g;
    b = ((Obj *)s)->b;
    a = ((Obj *)s)->a;
    SetColor((Obj *)s, r, g, b, a);
}

struct Vec4View : Vec4 {
    float &operator[](int i) { return (&x)[i]; }
};

extern Rgba D_08AEFEE0;

Rgba ColorAnim_GetColor(void *m, Vec4View *t)
{
    Vec4View c;
    if (t) {
        c[0] = ((unsigned char *)m)[0x20] * ((float *)m)[4] * (*t)[0];
        c[1] = ((unsigned char *)m)[0x21] * ((float *)m)[5] * (*t)[1];
        c[2] = ((unsigned char *)m)[0x22] * ((float *)m)[6] * (*t)[2];
        c[3] = ((unsigned char *)m)[0x23] * ((float *)m)[7] * (*t)[3];
    } else {
        c[0] = ((unsigned char *)m)[0x20] * ((float *)m)[4];
        c[1] = ((unsigned char *)m)[0x21] * ((float *)m)[5];
        c[2] = ((unsigned char *)m)[0x22] * ((float *)m)[6];
        c[3] = ((unsigned char *)m)[0x23] * ((float *)m)[7];
    }
    c[0] = c[0] >= 0.0f ? (c[0] <= 255.0f ? c[0] : 255.0f) : 0.0f;
    c[1] = c[1] >= 0.0f ? (c[1] <= 255.0f ? c[1] : 255.0f) : 0.0f;
    c[2] = c[2] >= 0.0f ? (c[2] <= 255.0f ? c[2] : 255.0f) : 0.0f;
    c[3] = c[3] >= 0.0f ? (c[3] <= 255.0f ? c[3] : 255.0f) : 0.0f;
    D_08AEFEE0.r = (int)c[0];
    D_08AEFEE0.g = (int)c[1];
    D_08AEFEE0.b = (int)c[2];
    D_08AEFEE0.a = (int)c[3];
    return D_08AEFEE0;
}
