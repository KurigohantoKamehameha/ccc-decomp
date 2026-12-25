#include "game/effect_camera_funcs.h"
#include "game/effect_globals.h"
#include "game/force_anim_globals.h"
#include "game/gfx_vertex.h"
#include "game/key_anim_funcs.h"
#include "game/lens_flare_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void sceKernelDcacheWritebackRange(void *, int);
}

void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *point)
{
    Vec3 dir;
    Vec3 center;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    Vfpu_Vec3Sub(&dir, &center, (void *)point);
    dir.z = 0.0f;
    Vfpu_Vec3Normalize(&dir, &dir);
    Vfpu_Vec3Scale(out, &dir, 552.0f);
    Vfpu_Vec3Add(out, out, (void *)point);
    if (out->x < 0.0f)
        out->x = 0.0f;
    if (out->x > 480.0f)
        out->x = 480.0f;
    if (out->y < 0.0f)
        out->y = 0.0f;
    if (out->y > 272.0f)
        out->y = 272.0f;
}

typedef struct Key {
    unsigned short t;
    char pad[0xE];
    float f;
} Key;

typedef struct Trail {
    char pad[8];
    void *keys;
    char padC[0xC8 - 0xC];
    float limit;
} Trail;

typedef struct Cam {
    char pad[0x38C];
    float shift;
} Cam;

int LensFlare_BuildKeys(Vec3 *out, int count, Trail *trail, Vec3 *from, Vec3 *to)
{
    Vec3 delta;
    Vec3 offset;
    float x;
    float shift;
    int i;
    Key *key;
    LensFlare_GetEndPoint(to, from);
    Vfpu_Vec3Sub(&delta, to, from);
    x = from->x;
    if (x < 240.0f) {
        shift = D_08A1F750 * 0.5f * (x * 2.0f / 480.0f);
    } else if (x > 240.0f) {
        shift = -(D_08A1F750 * 0.5f * (480.0f / x * 2.0f));
    } else {
        shift = 0.0f;
    }
    ((Cam *)g_EffectWorkBuffer)->shift = shift;
    for (i = 0; i < count; i++) {
        key = (Key *)KeyAnim_GetKey((int)trail->keys, 0x20, i);
        Vfpu_Vec3Scale(&offset, &delta, key->f);
        Vfpu_Vec3Add(&out[i], from, &offset);
        if ((float)key->t >= trail->limit)
            return i + 1;
    }
    return 0;
}

typedef struct D {
    int f0;
    Vec3 pos;
    char p10[0x30];
    unsigned char n;
    char p41[3];
    char list[0x320];
    char tbl[0x2C];
    float sx, sy;
    char p398[4];
    char flags;
} D;

typedef struct O {
    char p[0x4C];
    Vec3 pos;
} O;

void LensFlare_Build(void *flare)
{
    D *work = (D *)&g_EffectWorkBuffer;
    Vec3 screenPos = {0.0f, 0.0f, 0.0f};
    Vec3 endPos;
    char keys[0x78];
    float x, y;
    sceVfpuMemcpy((unsigned int *)&work->pos, (const unsigned int *)(&((O *)flare)->pos), sizeof(Vec3));
    EffectCamera_ProjectPoint(&screenPos, &work->pos);
    x = screenPos.x;
    y = screenPos.y;
    work->sx = x;
    work->sy = y;
    work->flags &= ~1;
    if (x < 0.0f || !(x <= 480.0f) || y < 0.0f || !(y <= 272.0f))
        return;
    sceVfpuMemset((unsigned char *)keys, 0, sizeof(keys));
    work->n = LensFlare_BuildKeys((Vec3 *)keys, 10, (Trail *)((O *)flare), &screenPos, &endPos);
    LensFlare_BuildQuads(
        (LensFlareQuad *)work->list, (unsigned int *)work->tbl, work->n, (Vec3 *)keys, (Obj4EF *)((O *)flare));
    work->flags |= 1;
}

struct Sub10 {
    char pad0[0xA];
    unsigned short g;
    unsigned short b;
    unsigned short a;
};

struct Sub20 {
    float f00;
    float f04;
    float w;
    float h;
};

struct Obj4EF {
    int f00;
    int f04;
    void *shapeKeys;
    char pad0C[0x1C];
    void *colorKeys;
};

struct LensFlareQuad {
    struct TexVertex v[4];
};

struct Global4EF {
    char pad0[0x38C];
    float rotation;
};

void LensFlare_BuildQuads(LensFlareQuad *quads, unsigned int *colors, int count, Vec3 *positions, Obj4EF *flare)
{
    int i;
    float half = 0.5f;
    i = 0;
    if (i < count) {
        struct Global4EF *work = (Global4EF *)&g_EffectWorkBuffer;
        unsigned int *color = colors;
        struct LensFlareQuad *quad = quads;
        struct Vec3 *pos = positions;
        do {
            struct Sub10 *colorKey = (struct Sub10 *)KeyAnim_GetKey((int)flare->colorKeys, 0x10, i);
            struct Sub20 *shapeKey = (struct Sub20 *)KeyAnim_GetKey((int)flare->shapeKeys, 0x20, i);
            float halfWidth = half * shapeKey->w;
            float halfHeight = half * shapeKey->h;
            struct Mat4 matrix;
            unsigned int packedColor;
            Vfpu_Mat4Identity(&matrix);
            sceVfpuMatrix4RotZ(&matrix, &matrix, work->rotation);
            packedColor = (colorKey->g << 8) | colorKey->a;
            packedColor |= (colorKey->a << 24);
            packedColor |= (colorKey->b << 16);
            *color = packedColor;
            quad->v[0].u = 0.0f;
            quad->v[0].v = 0.0f;
            quad->v[0].x = pos->x - halfWidth;
            quad->v[0].y = pos->y - halfHeight;
            quad->v[0].z = 0.0f;
            quad->v[1].u = 0.0f;
            quad->v[1].v = 1.0f;
            quad->v[1].x = pos->x - halfWidth;
            quad->v[1].y = pos->y + halfHeight;
            quad->v[1].z = 0.0f;
            quad->v[2].u = 1.0f;
            quad->v[2].v = 0.0f;
            quad->v[2].x = pos->x + halfWidth;
            quad->v[2].y = pos->y - halfHeight;
            quad->v[2].z = 0.0f;
            quad->v[3].u = 1.0f;
            quad->v[3].v = 1.0f;
            quad->v[3].x = pos->x + halfWidth;
            quad->v[3].y = pos->y + halfHeight;
            quad->v[3].z = 0.0f;
            sceKernelDcacheWritebackRange(quads[i].v, 0x50);
            color++;
            pos++;
            quad++;
            i++;
        } while (i < count);
    }
}
