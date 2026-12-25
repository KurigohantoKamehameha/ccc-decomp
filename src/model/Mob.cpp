#include "game/mob.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_anim.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/res_table_funcs.h"
#include "game/script_state.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
int Mob_SampleTrack(Mob *, MobKey *, MobAnim *, int, int, int);
}

void Mob_UpdateParts(MobLayout *mobLayout, int u, Mat4 *m, Mat4 *out)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        RenderTask *it = &((RenderTask *)mobLayout->parts)[i];
        if (it->flags & 1) {
            RenderTask_BuildMatrix(mobLayout, i, it, 0);
            if (i == 0) {
                if (out)
                    memcpy(out, &it->matrix, 0x40);
                if (m) {
                    Mat4 a, b;
                    memcpy(&b, m, 0x40);
                    memcpy(&a, &it->matrix, 0x40);
                    Vfpu_Mat4Mul(&a, &b, &a);
                    memcpy(&it->matrix, &a, 0x40);
                }
            }
        }
    }
}

struct S34 {
    int x;
    char pad[0x30];
};

struct S28 {
    int x;
    char pad[0x24];
};

struct P2 {
    int a;
    char *b;
};

int Mob_GetTrackLength(Mob *o, MobAnim *mobAnim, int k)
{
    int fl = mobAnim->flags & 2;
    P2 *p = &((P2 *)mobAnim->tracks)[k];
    char *b = p->b;
    int a = p->a;
    if (fl)
        return ((S34 *)b)[a - 1].x + o->extraFrames;
    return ((S28 *)b)[a - 1].x + o->extraFrames;
}

struct WideKey {
    int time;
    char p4[0x30];
};

struct Key {
    int time;
    char p4[0x24];
};

struct Channel {
    int count;
    Key *keys;
};

struct Track {
    short flags;
    char p2[0xA];
    Channel *channels;
};

template <class T> static inline T *KeyAt(void *keys, unsigned int i)
{
    return (T *)keys + i;
}

void Mob_FindKeys(Mob *s, Track *track, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset)
{
    int i;
    void *a = 0, *b = 0;
    int a0 = 0, b0 = 0;
    int wide = track->flags & 2;
    Channel *c = &track->channels[idx];
    int n = c->count;
    if (wide) {
        WideKey *keys = (WideKey *)c->keys;
        for (i = 0; i < n; i++) {
            WideKey *timed = KeyAt<WideKey>(keys, i);
            WideKey *k = &keys[i];
            if (i >= s->extraFromKey) {
                if ((timed->time + s->extraFrames) << 8 >= time) {
                    b = k;
                    b0 = s->extraFrames;
                    break;
                }
                a0 = s->extraFrames;
            } else {
                if (KeyAt<Key>(c->keys, i)->time << 8 >= time) {
                    b = k;
                    break;
                }
            }
            a = k;
        }
    } else {
        for (i = 0; i < n; i++) {
            int t = c->keys[i].time;
            Key *k = &c->keys[i];
            if (i >= s->extraFromKey) {
                if ((t + s->extraFrames) << 8 >= time) {
                    b = k;
                    b0 = s->extraFrames;
                    break;
                }
                a0 = s->extraFrames;
            } else {
                if (t << 8 >= time) {
                    b = k;
                    break;
                }
            }
            a = k;
        }
    }
    *((void **)prev) = a;
    *((void **)next) = b;
    *prevOffset = a0;
    *nextOffset = b0;
}

void Mob_LerpWideKey(Mob *self, MobKey *mobKey, const MobKey *mobKey2, const MobKey *mobKey22, float dur, float t)
{
    float D = dur * (1.0f / 256);
    float T = t * (1.0f / 256);
    mobKey->x = mobKey2->x + (mobKey22->x - mobKey2->x) / D * T;
    mobKey->y = mobKey2->y + (mobKey22->y - mobKey2->y) / D * T;
    mobKey->scaleX = mobKey2->scaleX + (mobKey22->scaleX - mobKey2->scaleX) / D * T;
    mobKey->scaleY = mobKey2->scaleY + (mobKey22->scaleY - mobKey2->scaleY) / D * T;
    mobKey->rotZ = mobKey2->rotZ + (mobKey22->rotZ - mobKey2->rotZ) / D * T;
    mobKey->color.word = -1;
    mobKey->color2 = 0;
}

int Mob_Play(Mob *m, int anim, int frame, int loop)
{
    int r;
    if (loop) {
        m->flags |= 0x20;
        loop = 0;
        r = (int)Mob_StartAnim(m, anim, frame, loop);
        if (m == 0)
            goto fail;
        Mob_SetTime(m, -1);
        return r;
    }
    m->flags &= ~0x20;
    return (int)Mob_StartAnim(m, anim, frame, 0);
fail:
    return 0;
}

void Mob_UpdateOwnerParts(Mob *k)
{
    Mob_UpdateParts((MobLayout *)k->layout, 0, (Mat4 *)((int *)&k->matrix), (Mat4 *)k->color);
}

struct B {
    int a, b, length;
};

struct A {
    int a;
    B *item;
};

static inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void Mob_SetTime(Mob *o, int v)
{
    if (v == -1) {
        if (((A *)o->anim))
            o->time = (((A *)o->anim)->item->length + o->extraFrames) << 8;
    } else {
        o->time = v << 8;
        o->time = Min((((A *)o->anim)->item->length + o->extraFrames) << 8, o->time);
    }
}

int Mob_GetLength(Mob *m)
{
    if (((A *)m->anim))
        return ((A *)m->anim)->item->length + m->extraFrames;
    return 0;
}

typedef struct LerpKeyKey {
    float f0, x, y, w, h, f14, f18, rot, f20, f24;
    int c0, c1;
    int flags;
} LerpKeyKey;

#define LERP(OUT, A, B)                                                                                                \
    if (f & (A))                                                                                                       \
        v0 += (v1 - v0) * (float)n0 / (float)d0;                                                                       \
    else if (f & (B))                                                                                                  \
        v0 = v1 + (v0 - v1) * (float)n1 / (float)d1;                                                                   \
    else                                                                                                               \
        v0 += (v1 - v0) / len * t;                                                                                     \
    OUT = v0;
#define MIX(a, b) (unsigned char)((float)(a) + ((float)(b) - (float)(a)) / len * t)
#define MC(OUT, C0, C1)                                                                                                \
    do {                                                                                                               \
        int _c0 = (C0);                                                                                                \
        unsigned int _r = _c0 & 0xFF;                                                                                  \
        int _c1 = (C1);                                                                                                \
        unsigned int _b = (_c0 >> 16) & 0xFF;                                                                          \
        unsigned int _g = (_c0 >> 8) & 0xFF;                                                                           \
        unsigned int _a = (_c0 >> 24) & 0xFF;                                                                          \
        _r = MIX(_r, (unsigned int)(_c1 & 0xFF));                                                                      \
        _b = MIX(_b, (unsigned int)((_c1 >> 16) & 0xFF)) << 16;                                                        \
        _g = (MIX(_g, (unsigned int)((_c1 >> 8) & 0xFF)) << 8) | _r;                                                   \
        _a = (MIX(_a, (unsigned int)((_c1 >> 24) & 0xFF)) << 24) | _b;                                                 \
        OUT = _g | _a;                                                                                                 \
    } while (0)

void Mob_LerpKey(Mob *self, void *d, void *a, void *b, float len, float t)
{
    float v0, v1;
    int f;
    int n0 = 1, d0 = 1, n1 = 1, d1 = 1;
    len *= 1.0f / 256.0f;
    t *= 1.0f / 256.0f;
    f = ((LerpKeyKey *)b)->flags;
    ((LerpKeyKey *)d)->flags = f;
    v0 = ((LerpKeyKey *)a)->x;
    v1 = ((LerpKeyKey *)b)->x;
    if (f & 0xD3) {
        n0 = (int)(t * t);
        d0 = (int)(len * len);
        while (n0 > 0x40000) {
            n0 /= 2;
            d0 /= 2;
        }
    }
    if (f & 0x32C) {
        n1 = (int)(len - t);
        n1 *= n1;
        d1 = (int)(len * len);
        while (n1 > 0x40000) {
            n1 /= 2;
            d1 /= 2;
        }
    }
    LERP(((LerpKeyKey *)d)->x, 1, 4)
    v0 = ((LerpKeyKey *)a)->y;
    v1 = ((LerpKeyKey *)b)->y;
    LERP(((LerpKeyKey *)d)->y, 2, 8)
    v0 = ((LerpKeyKey *)a)->w;
    v1 = ((LerpKeyKey *)b)->w;
    LERP(((LerpKeyKey *)d)->w, 0x40, 0x100)
    v0 = ((LerpKeyKey *)a)->h;
    v1 = ((LerpKeyKey *)b)->h;
    LERP(((LerpKeyKey *)d)->h, 0x80, 0x200)
    v0 = ((LerpKeyKey *)a)->rot;
    v1 = ((LerpKeyKey *)b)->rot;
    LERP(((LerpKeyKey *)d)->rot, 0x10, 0x20)
    MC(((LerpKeyKey *)d)->c0, ((LerpKeyKey *)a)->c0, ((LerpKeyKey *)b)->c0);
    MC(((LerpKeyKey *)d)->c1, ((LerpKeyKey *)a)->c1, ((LerpKeyKey *)b)->c1);
}

typedef struct Pack {
    void *p0;
    int id;
    int n;
    MobAnimEntry *items;
} Pack;

static inline void Apply4(Mob *o, MobPart *p, MobKey *k, MobAnim *h, int i, int t)
{
    if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) {
        p->imageIndex = ((MobKey *)o->keys)[i].imageIndex;
        p->drawOrder = ((MobKey *)o->keys)[i].drawOrder;
        p->color.word = ((MobKey *)o->keys)[i].color.word;
    }
}

MobAnimEntry *Mob_StartAnim(Mob *o, int pack, int id, int frame)
{
    Script *m = o->layout;
    MobAnimEntry *e = 0;
    int i, j;
    if (pack == -1) {
        for (i = 0; i < o->packCount; i++) {
            Pack *p = (Pack *)ResTable_Get(o->packs[i]);
            if (p)
                for (j = 0; j < p->n; j++)
                    if (p->items[j].id == id) {
                        e = &p->items[j];
                        break;
                    }
        }
    } else
        e = (MobAnimEntry *)ResTable_GetItem(o->packs[pack], id);
    if (e) {
        if (((int)o->flags) & 4) {
            Mat44A a, b;
            Vfpu_Mat4Identity(&a);
            if (((MobAnimEntry *)o->anim)) {
                Vec4A v;
                Mat44A s;
                sceVfpuMatrix4RotY(&a, &a, ((MobKey *)o->keys)->rotY * 0.017453292f);
                sceVfpuMatrix4RotX(&a, &a, ((MobKey *)o->keys)->rotX * 0.017453292f);
                sceVfpuMatrix4RotZ(&a, &a, ((MobKey *)o->keys)->rotZ * 0.017453292f);
                v.x = ((MobKey *)o->keys)->x;
                v.y = ((MobKey *)o->keys)->y;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4Translate(&a, &a, &v);
                v.x = ((MobKey *)o->keys)->scaleX / 100.0f + 1.0f;
                v.y = ((MobKey *)o->keys)->scaleY / 100.0f + 1.0f;
                v.z = 1.0f;
                v.w = 1.0f;
                Vfpu_Mat4Identity(&s);
                s.m[0][0] = v.x;
                s.m[1][1] = v.y;
                s.m[2][2] = v.z;
                Vfpu_Mat4Mul(&a, &a, &s);
            }
            memcpy(&b, ((Mat44A *)&o->matrix), sizeof(Mat44A));
            Vfpu_Mat4Mul(&b, &b, &a);
            memcpy(((Mat44A *)&o->matrix), &b, sizeof(Mat44A));
        }
        o->anim = (void *)e;
        o->animIndex = id;
        o->time = frame << 8;
        o->packIndex = pack;
        o->extraFromKey = -1;
        o->extraFrames = 0;
        if (((MobAnimEntry *)o->anim))
            for (i = 0; i < m->taskCount; i++) {
                MobPart *p = &((MobPart *)m->tasks)[i];
                if (p->flags & 1) {
                    if (((MobAnimEntry *)o->anim)->anim->flags & 2)
                        Apply4(o, p, ((MobKey *)o->keys), ((MobAnimEntry *)o->anim)->anim, i, o->time);
                    else
                        Apply4(o, p, ((MobKey *)o->keys), ((MobAnimEntry *)o->anim)->anim, i, o->time);
                    ((MobKey *)o->keys)[i].flags |= 0x10000;
                }
            }
    }
    o->flags &= ~2;
    return ((MobAnimEntry *)o->anim);
}

static inline void Apply(Mob *o, MobPart *p, MobAnim *h, int i, int t, MobKey *k)
{
    if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) {
        p->imageIndex = ((MobKey *)o->keys)[i].imageIndex;
        p->drawOrder = ((MobKey *)o->keys)[i].drawOrder;
        p->color.word = ((MobKey *)o->keys)[i].color.word;
    }
}

void Mob_Update(Mob *o)
{
    Script *m = o->layout;
    Mat44A a;
    int i;
    if (!((MobAnimEntry *)o->anim))
        return;
    if (((int)o->flags) & 0x20) {
        o->time -= o->step;
        o->flags &= ~0x40;
        if (o->time <= 0) {
            if (((int)o->flags) & 1) {
                o->time = (((MobAnimEntry *)o->anim)->anim->length + o->extraFrames) << 8;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)m->tasks)->mtx);
                    memcpy(((Mat44A *)&o->matrix), &a, sizeof(Mat44A));
                }
                o->flags |= 0x40;
            } else {
                o->time = 0;
                o->flags |= 2;
            }
        }
    } else {
        int end;
        o->time += o->step;
        o->flags &= ~0x40;
        end = (((MobAnimEntry *)o->anim)->anim->length + o->extraFrames) << 8;
        if (o->time >= end) {
            if (((int)o->flags) & 1) {
                o->time = 0;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)m->tasks)->mtx);
                    memcpy(((Mat44A *)&o->matrix), &a, sizeof(Mat44A));
                }
                o->flags |= 0x40;
            } else {
                o->time = end;
                o->flags |= 2;
            }
        }
    }
    for (i = 0; i < m->taskCount; i++) {
        MobPart *p = &((MobPart *)m->tasks)[i];
        if (p->flags & 1) {
            if (((MobAnimEntry *)o->anim)->anim->flags & 2)
                Apply(o, p, ((MobAnimEntry *)o->anim)->anim, i, o->time, ((MobKey *)o->keys));
            else
                Apply(o, p, ((MobAnimEntry *)o->anim)->anim, i, o->time, ((MobKey *)o->keys));
        }
    }
}
