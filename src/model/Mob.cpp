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

void Mob_UpdateParts(MobLayout *mobLayout, int unused, Mat4 *matrix, Mat4 *out)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        RenderTask *task = &((RenderTask *)mobLayout->parts)[i];
        if (task->flags & 1) {
            RenderTask_BuildMatrix(mobLayout, i, task, 0);
            if (i == 0) {
                if (out)
                    memcpy(out, &task->matrix, 0x40);
                if (matrix) {
                    Mat4 a, b;
                    memcpy(&b, matrix, 0x40);
                    memcpy(&a, &task->matrix, 0x40);
                    Vfpu_Mat4Mul(&a, &b, &a);
                    memcpy(&task->matrix, &a, 0x40);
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

int Mob_GetTrackLength(Mob *mob, MobAnim *mobAnim, int trackIndex)
{
    int isWide = mobAnim->flags & 2;
    P2 *p = &((P2 *)mobAnim->tracks)[trackIndex];
    char *b = p->b;
    int a = p->a;
    if (isWide)
        return ((S34 *)b)[a - 1].x + mob->extraFrames;
    return ((S28 *)b)[a - 1].x + mob->extraFrames;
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

void Mob_FindKeys(Mob *mob, Track *track, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset)
{
    int i;
    void *prevKey = 0, *nextKey = 0;
    int prevOff = 0, nextOff = 0;
    int wide = track->flags & 2;
    Channel *channel = &track->channels[idx];
    int count = channel->count;
    if (wide) {
        WideKey *keys = (WideKey *)channel->keys;
        for (i = 0; i < count; i++) {
            WideKey *timed = KeyAt<WideKey>(keys, i);
            WideKey *key = &keys[i];
            if (i >= mob->extraFromKey) {
                if ((timed->time + mob->extraFrames) << 8 >= time) {
                    nextKey = key;
                    nextOff = mob->extraFrames;
                    break;
                }
                prevOff = mob->extraFrames;
            } else {
                if (KeyAt<Key>(channel->keys, i)->time << 8 >= time) {
                    nextKey = key;
                    break;
                }
            }
            prevKey = key;
        }
    } else {
        for (i = 0; i < count; i++) {
            int t = channel->keys[i].time;
            Key *key = &channel->keys[i];
            if (i >= mob->extraFromKey) {
                if ((t + mob->extraFrames) << 8 >= time) {
                    nextKey = key;
                    nextOff = mob->extraFrames;
                    break;
                }
                prevOff = mob->extraFrames;
            } else {
                if (t << 8 >= time) {
                    nextKey = key;
                    break;
                }
            }
            prevKey = key;
        }
    }
    *((void **)prev) = prevKey;
    *((void **)next) = nextKey;
    *prevOffset = prevOff;
    *nextOffset = nextOff;
}

void Mob_LerpWideKey(Mob *self, MobKey *mobKey, const MobKey *mobKey2, const MobKey *mobKey22, float dur, float t)
{
    float duration = dur * (1.0f / 256);
    float time = t * (1.0f / 256);
    mobKey->x = mobKey2->x + (mobKey22->x - mobKey2->x) / duration * time;
    mobKey->y = mobKey2->y + (mobKey22->y - mobKey2->y) / duration * time;
    mobKey->scaleX = mobKey2->scaleX + (mobKey22->scaleX - mobKey2->scaleX) / duration * time;
    mobKey->scaleY = mobKey2->scaleY + (mobKey22->scaleY - mobKey2->scaleY) / duration * time;
    mobKey->rotZ = mobKey2->rotZ + (mobKey22->rotZ - mobKey2->rotZ) / duration * time;
    mobKey->color.word = -1;
    mobKey->color2 = 0;
}

int Mob_Play(Mob *mob, int anim, int frame, int loop)
{
    int result;
    if (loop) {
        mob->flags |= 0x20;
        loop = 0;
        result = (int)Mob_StartAnim(mob, anim, frame, loop);
        if (mob == 0)
            goto fail;
        Mob_SetTime(mob, -1);
        return result;
    }
    mob->flags &= ~0x20;
    return (int)Mob_StartAnim(mob, anim, frame, 0);
fail:
    return 0;
}

void Mob_UpdateOwnerParts(Mob *mob)
{
    Mob_UpdateParts((MobLayout *)mob->layout, 0, (Mat4 *)((int *)&mob->matrix), (Mat4 *)mob->color);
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

void Mob_SetTime(Mob *mob, int time)
{
    if (time == -1) {
        if (((A *)mob->anim))
            mob->time = (((A *)mob->anim)->item->length + mob->extraFrames) << 8;
    } else {
        mob->time = time << 8;
        mob->time = Min((((A *)mob->anim)->item->length + mob->extraFrames) << 8, mob->time);
    }
}

int Mob_GetLength(Mob *mob)
{
    if (((A *)mob->anim))
        return ((A *)mob->anim)->item->length + mob->extraFrames;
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

void Mob_LerpKey(Mob *self, void *dst, void *prev, void *next, float len, float t)
{
    float v0, v1;
    int f;
    int n0 = 1, d0 = 1, n1 = 1, d1 = 1;
    len *= 1.0f / 256.0f;
    t *= 1.0f / 256.0f;
    f = ((LerpKeyKey *)next)->flags;
    ((LerpKeyKey *)dst)->flags = f;
    v0 = ((LerpKeyKey *)prev)->x;
    v1 = ((LerpKeyKey *)next)->x;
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
    LERP(((LerpKeyKey *)dst)->x, 1, 4)
    v0 = ((LerpKeyKey *)prev)->y;
    v1 = ((LerpKeyKey *)next)->y;
    LERP(((LerpKeyKey *)dst)->y, 2, 8)
    v0 = ((LerpKeyKey *)prev)->w;
    v1 = ((LerpKeyKey *)next)->w;
    LERP(((LerpKeyKey *)dst)->w, 0x40, 0x100)
    v0 = ((LerpKeyKey *)prev)->h;
    v1 = ((LerpKeyKey *)next)->h;
    LERP(((LerpKeyKey *)dst)->h, 0x80, 0x200)
    v0 = ((LerpKeyKey *)prev)->rot;
    v1 = ((LerpKeyKey *)next)->rot;
    LERP(((LerpKeyKey *)dst)->rot, 0x10, 0x20)
    MC(((LerpKeyKey *)dst)->c0, ((LerpKeyKey *)prev)->c0, ((LerpKeyKey *)next)->c0);
    MC(((LerpKeyKey *)dst)->c1, ((LerpKeyKey *)prev)->c1, ((LerpKeyKey *)next)->c1);
}

typedef struct Pack {
    void *p0;
    int id;
    int n;
    MobAnimEntry *items;
} Pack;

static inline void Apply4(Mob *mob, MobPart *part, MobKey *key, MobAnim *anim, int i, int t)
{
    if (Mob_SampleTrack(mob, &key[i], anim, i, t, 0)) {
        part->imageIndex = ((MobKey *)mob->keys)[i].imageIndex;
        part->drawOrder = ((MobKey *)mob->keys)[i].drawOrder;
        part->color.word = ((MobKey *)mob->keys)[i].color.word;
    }
}

MobAnimEntry *Mob_StartAnim(Mob *mob, int pack, int id, int frame)
{
    Script *script = mob->layout;
    MobAnimEntry *entry = 0;
    int i, j;
    if (pack == -1) {
        for (i = 0; i < mob->packCount; i++) {
            Pack *pack = (Pack *)ResTable_Get(mob->packs[i]);
            if (pack)
                for (j = 0; j < pack->n; j++)
                    if (pack->items[j].id == id) {
                        entry = &pack->items[j];
                        break;
                    }
        }
    } else
        entry = (MobAnimEntry *)ResTable_GetItem(mob->packs[pack], id);
    if (entry) {
        if (((int)mob->flags) & 4) {
            Mat44A a, b;
            Vfpu_Mat4Identity(&a);
            if (((MobAnimEntry *)mob->anim)) {
                Vec4A v;
                Mat44A s;
                sceVfpuMatrix4RotY(&a, &a, ((MobKey *)mob->keys)->rotY * 0.017453292f);
                sceVfpuMatrix4RotX(&a, &a, ((MobKey *)mob->keys)->rotX * 0.017453292f);
                sceVfpuMatrix4RotZ(&a, &a, ((MobKey *)mob->keys)->rotZ * 0.017453292f);
                v.x = ((MobKey *)mob->keys)->x;
                v.y = ((MobKey *)mob->keys)->y;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4Translate(&a, &a, &v);
                v.x = ((MobKey *)mob->keys)->scaleX / 100.0f + 1.0f;
                v.y = ((MobKey *)mob->keys)->scaleY / 100.0f + 1.0f;
                v.z = 1.0f;
                v.w = 1.0f;
                Vfpu_Mat4Identity(&s);
                s.m[0][0] = v.x;
                s.m[1][1] = v.y;
                s.m[2][2] = v.z;
                Vfpu_Mat4Mul(&a, &a, &s);
            }
            memcpy(&b, ((Mat44A *)&mob->matrix), sizeof(Mat44A));
            Vfpu_Mat4Mul(&b, &b, &a);
            memcpy(((Mat44A *)&mob->matrix), &b, sizeof(Mat44A));
        }
        mob->anim = (void *)entry;
        mob->animIndex = id;
        mob->time = frame << 8;
        mob->packIndex = pack;
        mob->extraFromKey = -1;
        mob->extraFrames = 0;
        if (((MobAnimEntry *)mob->anim))
            for (i = 0; i < script->taskCount; i++) {
                MobPart *part = &((MobPart *)script->tasks)[i];
                if (part->flags & 1) {
                    if (((MobAnimEntry *)mob->anim)->anim->flags & 2)
                        Apply4(mob, part, ((MobKey *)mob->keys), ((MobAnimEntry *)mob->anim)->anim, i, mob->time);
                    else
                        Apply4(mob, part, ((MobKey *)mob->keys), ((MobAnimEntry *)mob->anim)->anim, i, mob->time);
                    ((MobKey *)mob->keys)[i].flags |= 0x10000;
                }
            }
    }
    mob->flags &= ~2;
    return ((MobAnimEntry *)mob->anim);
}

static inline void Apply(Mob *mob, MobPart *part, MobAnim *anim, int i, int t, MobKey *key)
{
    if (Mob_SampleTrack(mob, &key[i], anim, i, t, 0)) {
        part->imageIndex = ((MobKey *)mob->keys)[i].imageIndex;
        part->drawOrder = ((MobKey *)mob->keys)[i].drawOrder;
        part->color.word = ((MobKey *)mob->keys)[i].color.word;
    }
}

void Mob_Update(Mob *mob)
{
    Script *script = mob->layout;
    Mat44A a;
    int i;
    if (!((MobAnimEntry *)mob->anim))
        return;
    if (((int)mob->flags) & 0x20) {
        mob->time -= mob->step;
        mob->flags &= ~0x40;
        if (mob->time <= 0) {
            if (((int)mob->flags) & 1) {
                mob->time = (((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8;
                if (((int)mob->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&mob->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)script->tasks)->mtx);
                    memcpy(((Mat44A *)&mob->matrix), &a, sizeof(Mat44A));
                }
                mob->flags |= 0x40;
            } else {
                mob->time = 0;
                mob->flags |= 2;
            }
        }
    } else {
        int end;
        mob->time += mob->step;
        mob->flags &= ~0x40;
        end = (((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8;
        if (mob->time >= end) {
            if (((int)mob->flags) & 1) {
                mob->time = 0;
                if (((int)mob->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&mob->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)script->tasks)->mtx);
                    memcpy(((Mat44A *)&mob->matrix), &a, sizeof(Mat44A));
                }
                mob->flags |= 0x40;
            } else {
                mob->time = end;
                mob->flags |= 2;
            }
        }
    }
    for (i = 0; i < script->taskCount; i++) {
        MobPart *part = &((MobPart *)script->tasks)[i];
        if (part->flags & 1) {
            if (((MobAnimEntry *)mob->anim)->anim->flags & 2)
                Apply(mob, part, ((MobAnimEntry *)mob->anim)->anim, i, mob->time, ((MobKey *)mob->keys));
            else
                Apply(mob, part, ((MobAnimEntry *)mob->anim)->anim, i, mob->time, ((MobKey *)mob->keys));
        }
    }
}
