#include "game/mob.h"
#include "game/layout_camera.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_anim.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/mob_task_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/res_table_funcs.h"
#include "game/script_state.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void Mob_UpdateParts(MobLayout *mobLayout, int unused, Mat4 *matrix, Mat4 *out)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        RenderTask *task = &((RenderTask *)mobLayout->parts)[i];
        if (task->flags & RENDER_TASK_SHOWN) {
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

int Mob_GetTrackLength(Mob *mob, MobAnim *mobAnim, int trackIndex)
{
    int isWide = mobAnim->flags & MOB_ANIM_FULL_KEYS;
    MobAnimTrack *track = &mobAnim->tracks[trackIndex];
    char *keys = (char *)track->keys;
    int keyCount = track->keyCount;
    if (isWide)
        return ((MobKey *)keys)[keyCount - 1].time + mob->extraFrames;
    return ((MobKeyShort *)keys)[keyCount - 1].time + mob->extraFrames;
}

template <class T> static inline T *KeyAt(void *keys, unsigned int i)
{
    return (T *)keys + i;
}

struct ShortTrack {
    int keyCount;
    MobKeyShort *keys;
};

void Mob_FindKeys(Mob *mob, MobAnim *anim, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset)
{
    int i;
    void *prevKey = 0, *nextKey = 0;
    int prevOff = 0, nextOff = 0;
    int wide = anim->flags & MOB_ANIM_FULL_KEYS;
    ShortTrack *track = (ShortTrack *)&anim->tracks[idx];
    int count = track->keyCount;
    if (wide) {
        MobKey *keys = (MobKey *)track->keys;
        for (i = 0; i < count; i++) {
            MobKey *timed = KeyAt<MobKey>(keys, i);
            MobKey *key = &keys[i];
            if (i >= mob->extraFromKey) {
                if ((timed->time + mob->extraFrames) << 8 >= time) {
                    nextKey = key;
                    nextOff = mob->extraFrames;
                    break;
                }
                prevOff = mob->extraFrames;
            } else {
                if (KeyAt<MobKeyShort>(track->keys, i)->time << 8 >= time) {
                    nextKey = key;
                    break;
                }
            }
            prevKey = key;
        }
    } else {
        for (i = 0; i < count; i++) {
            int t = track->keys[i].time;
            MobKeyShort *key = &track->keys[i];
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
        mob->flags |= MOB_BACKWARDS;
        loop = 0;
        result = (int)Mob_StartAnim(mob, anim, frame, loop);
        if (mob == 0)
            goto fail;
        Mob_SetTime(mob, -1);
        return result;
    }
    mob->flags &= ~MOB_BACKWARDS;
    return (int)Mob_StartAnim(mob, anim, frame, 0);
fail:
    return 0;
}

void Mob_UpdateOwnerParts(Mob *mob)
{
    Mob_UpdateParts((MobLayout *)mob->layout, 0, (Mat4 *)((int *)&mob->matrix), (Mat4 *)mob->color);
}

static inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void Mob_SetTime(Mob *mob, int time)
{
    if (time == -1) {
        if (mob->anim)
            mob->time = (((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8;
    } else {
        mob->time = time << 8;
        mob->time = Min((((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8, mob->time);
    }
}

int Mob_GetLength(Mob *mob)
{
    if (mob->anim)
        return ((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames;
    return 0;
}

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
    f = ((MobKey *)next)->flags;
    ((MobKey *)dst)->flags = f;
    v0 = ((MobKey *)prev)->x;
    v1 = ((MobKey *)next)->x;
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
    LERP(((MobKey *)dst)->x, 1, 4)
    v0 = ((MobKey *)prev)->y;
    v1 = ((MobKey *)next)->y;
    LERP(((MobKey *)dst)->y, 2, 8)
    v0 = ((MobKey *)prev)->scaleX;
    v1 = ((MobKey *)next)->scaleX;
    LERP(((MobKey *)dst)->scaleX, 0x40, 0x100)
    v0 = ((MobKey *)prev)->scaleY;
    v1 = ((MobKey *)next)->scaleY;
    LERP(((MobKey *)dst)->scaleY, 0x80, 0x200)
    v0 = ((MobKey *)prev)->rotZ;
    v1 = ((MobKey *)next)->rotZ;
    LERP(((MobKey *)dst)->rotZ, 0x10, 0x20)
    MC(((MobKey *)dst)->color.word, ((MobKey *)prev)->color.word, ((MobKey *)next)->color.word);
    MC(((MobKey *)dst)->color2, ((MobKey *)prev)->color2, ((MobKey *)next)->color2);
}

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
            MobAnimPack *animPack = (MobAnimPack *)ResTable_Get(mob->packs[i]);
            if (animPack)
                for (j = 0; j < animPack->count; j++)
                    if (animPack->items[j].id == id) {
                        entry = &animPack->items[j];
                        break;
                    }
        }
    } else
        entry = (MobAnimEntry *)ResTable_GetItem(mob->packs[pack], id);
    if (entry) {
        if (((int)mob->flags) & MOB_ROOT_MOTION) {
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
                if (part->flags & RENDER_TASK_SHOWN) {
                    if (((MobAnimEntry *)mob->anim)->anim->flags & MOB_ANIM_FULL_KEYS)
                        Apply4(mob, part, ((MobKey *)mob->keys), ((MobAnimEntry *)mob->anim)->anim, i, mob->time);
                    else
                        Apply4(mob, part, ((MobKey *)mob->keys), ((MobAnimEntry *)mob->anim)->anim, i, mob->time);
                    ((MobKey *)mob->keys)[i].flags |= MOB_KEY_CHANGED;
                }
            }
    }
    mob->flags &= ~MOB_ENDED;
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
    if (((int)mob->flags) & MOB_BACKWARDS) {
        mob->time -= mob->step;
        mob->flags &= ~MOB_JUST_LOOPED;
        if (mob->time <= 0) {
            if (((int)mob->flags) & MOB_LOOPS) {
                mob->time = (((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8;
                if (((int)mob->flags) & MOB_ROOT_MOTION) {
                    memcpy(&a, ((Mat44A *)&mob->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)script->tasks)->mtx);
                    memcpy(((Mat44A *)&mob->matrix), &a, sizeof(Mat44A));
                }
                mob->flags |= MOB_JUST_LOOPED;
            } else {
                mob->time = 0;
                mob->flags |= MOB_ENDED;
            }
        }
    } else {
        int end;
        mob->time += mob->step;
        mob->flags &= ~MOB_JUST_LOOPED;
        end = (((MobAnimEntry *)mob->anim)->anim->length + mob->extraFrames) << 8;
        if (mob->time >= end) {
            if (((int)mob->flags) & MOB_LOOPS) {
                mob->time = 0;
                if (((int)mob->flags) & MOB_ROOT_MOTION) {
                    memcpy(&a, ((Mat44A *)&mob->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)script->tasks)->mtx);
                    memcpy(((Mat44A *)&mob->matrix), &a, sizeof(Mat44A));
                }
                mob->flags |= MOB_JUST_LOOPED;
            } else {
                mob->time = end;
                mob->flags |= MOB_ENDED;
            }
        }
    }
    for (i = 0; i < script->taskCount; i++) {
        MobPart *part = &((MobPart *)script->tasks)[i];
        if (part->flags & RENDER_TASK_SHOWN) {
            if (((MobAnimEntry *)mob->anim)->anim->flags & MOB_ANIM_FULL_KEYS)
                Apply(mob, part, ((MobAnimEntry *)mob->anim)->anim, i, mob->time, ((MobKey *)mob->keys));
            else
                Apply(mob, part, ((MobAnimEntry *)mob->anim)->anim, i, mob->time, ((MobKey *)mob->keys));
        }
    }
}

void Mob_DrawParts(MobLayout *mobLayout, float x, float y, int c, int d)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        struct RenderTask *task = &((struct RenderTask *)mobLayout->parts)[i];
        if ((task->flags & RENDER_TASK_SHOWN) && Layout_DrawFrame(mobLayout, (MobPart *)task, c, d, x, y) == 2)
            return;
    }
}

void Mob_Draw(Script *script, float x, float y, int a)
{
    Mob_DrawParts((MobLayout *)script, x, y, -1, 0);
}

void Mob_SetFrame(Script *script, int frame)
{
    int i;
    for (i = 0; i < script->taskCount; i++) {
        if (script->tasks[i].flags & RENDER_TASK_SHOWN)
            script->tasks[i].frame = frame << 16;
    }
}

void Mob_SetPartFrame(Script *script, int part, int frame)
{
    if (script && script->tasks && part >= 0 && part < script->taskCount) {
        RenderTask *task = &script->tasks[part];
        task->frame = frame << 16;
    }
}

void Mob_SetPartFlags(Script *script, int flags)
{
    int i;
    for (i = 0; i < script->taskCount; i++)
        script->tasks[i].flags |= flags;
}

void Mob_ClearPartFlags(Script *script, int flags)
{
    int i;
    for (i = 0; i < script->taskCount; i++)
        script->tasks[i].flags &= ~flags;
}

void Mob_SetPriority(Script *script, int priority)
{
    int i;
    for (i = 0; i < script->taskCount; i++)
        script->tasks[i].priority = priority;
}

void Mob_NegatePriorities(Script *script)
{
    int i;
    for (i = 0; i < script->taskCount; i++) {
        RenderTask *task = &script->tasks[i];
        task->priority++;
        task->priority = -task->priority;
    }
}

void Mob_RestorePriorities(Script *script)
{
    int i;
    for (i = 0; i < script->taskCount; i++) {
        RenderTask *task = &script->tasks[i];
        task->priority = -task->priority;
        task->priority--;
    }
}

void Mob_SetPartPriority(Script *script, int part, int priority)
{
    if (script && script->tasks && part >= 0)
        script->tasks[part].priority = priority;
}

int Mob_GetPartPriority(Script *script, int part)
{
    if (!script || !script->tasks || part < 0)
        return -1;
    return script->tasks[part].priority;
}

int Mob_GetPartCount(Script *script)
{
    if (script)
        return script->taskCount;
    return 0;
}

void Mob_GetPartPos(Script *script, int part, void *pos)
{
    Vec3 *out = (Vec3 *)pos;
    RenderTask *task = &script->tasks[part];
    out->x = task->matrix.m[12];
    out->y = task->matrix.m[13];
    out->z = task->matrix.m[14];
}

void Mob_SetPartPos(Script *script, int part, const void *pos)
{
    if (script && script->tasks && part >= 0 && pos) {
        const Vec3 *src = (const Vec3 *)pos;
        RenderTask *task = &script->tasks[part];
        task->matrix.m[12] = src->x;
        task->matrix.m[13] = src->y;
        task->matrix.m[14] = src->z;
    }
}

void Mob_SetPartOffset(Script *script, int part, const void *offset)
{
    const Vec2 *src = (const Vec2 *)offset;
    if (script && script->tasks && part >= 0) {
        RenderTask *task = &script->tasks[part];
        task->position[0].offset = src->x;
        task->position[1].offset = src->y;
        task->flags |= RENDER_TASK_HAS_OFFSET;
    }
}

void Mob_MoveRootParts(Script *script, const Vec3A *offset)
{
    int i;
    if (!script || !script->tasks)
        return;
    for (i = 0; i < script->taskCount; i++) {
        RenderTask *part = &script->tasks[i];
        if ((part->flags & RENDER_TASK_SHOWN) && part->parent == -1) {
            part->position[0].current += offset->x;
            part->position[0].base = part->position[0].current;
            part->position[1].current += offset->y;
            part->position[1].base = part->position[1].current;
            part->position[2].current += offset->z;
            part->position[2].base = part->position[2].current;
            part->flags |= RENDER_TASK_MOVED;
        }
    }
}

void Mob_SetPartImage(Script *script, int part, int index, int image)
{
    if (script && script->tasks && part >= 0 && part < script->taskCount) {
        RenderTask *task = &script->tasks[part];
        if (task->flags & RENDER_TASK_SHOWN) {
            int n = index * 3 + 2;
            ((int *)task->data)[n] = image;
        }
    }
}

int Mob_GetPartImage(Script *script, int part, int index)
{
    RenderTask *task;
    int n;
    if (!script || !script->tasks || part < 0 || index < 0)
        return -1;
    task = &script->tasks[part];
    if (!(task->flags & RENDER_TASK_SHOWN))
        return -1;
    n = index * 3 + 2;
    return ((int *)task->data)[n];
}

int Mob_GetPartMatrix(Script *script, int part, float **mtx)
{
    if (script && script->tasks && part >= 0) {
        *mtx = script->tasks[part].matrix.m;
        return 1;
    }
    return 0;
}

int Mob_SetPartMatrix(Script *script, int part, const float *mtx)
{
    if (!script || !script->tasks || part < 0 || !mtx)
        return 0;
    script->tasks[part].matrix = *(const Mat4 *)mtx;
    return 1;
}

int Mob_ResetPartMatrix(Script *script, int part)
{
    if (!script || !script->tasks || part < 0)
        return 0;
    script->tasks[part].matrix = *(Mat4 *)script->mtx;
    return 1;
}

typedef struct PartName {
    char text[0x20];
} PartName;

int Mob_FindPart(Script *script, const char *name)
{
    PartName *names = (PartName *)((MobLayout *)script)->partNames;
    int i;
    if (names == 0)
        return -1;
    for (i = 0; i < script->taskCount; i++) {
        if (strcmp(names[i].text, name) == 0)
            return i;
    }
    return -1;
}

LayoutColor Mob_GetPartColor(Script *script, int part)
{
    LayoutColor none;
    if (!script || !script->tasks || part < 0 || part >= script->taskCount) {
        none.word = -1;
        return none;
    }
    return script->tasks[part].color.current;
}

void Mob_SetPartColor(Script *script, int part, LayoutColor color)
{
    if (script && script->tasks && part >= 0 && part < script->taskCount) {
        RenderTask *task = &script->tasks[part];
        task->color.current = color;
    }
}

void Mob_SetPartScale(Script *script, int part, const Vec2A *scale)
{
    if (script && script->tasks && part >= 0 && part < script->taskCount) {
        RenderTask *task = &script->tasks[part];
        task->scale[0].current = scale->x;
        task->scale[1].current = scale->y;
    }
}

void Mob_SetVar(LayoutRes *res, int var, int value)
{
    if (res->vars)
        res->vars[var] = value;
}

Mob *Mob_CreateOrFail(int slots, Script *script, int cap, unsigned int flags, void *source)
{
    MobLayout *layout = (MobLayout *)script;
    Mob *mob = 0;
    Mob *p;
    int i;
    Mat4 m;
    p = (Mob *)Mem_New(sizeof(Mob));
    if (p)
        mob = p;
    p = mob;
    if (cap == -1)
        cap = layout->count;
    p->flags = flags;
    p->layout = script;
    if (!(flags & MOB_SHARES_KEYS)) {
        unsigned int size = cap * sizeof(MobKey);
        p->keys = (MobKey *)Mem_NewArray(size);
        memset(p->keys, 0, size);
        layout->keys = p->keys;
    } else {
        p->keys = ((Mob *)source)->keys;
    }
    p->packs = (int *)Mem_NewArray(slots * 4);
    p->packCount = slots;
    for (i = 0; i < slots; i++)
        p->packs[i] = -1;
    p->step = 0x100;
    p->animIndex = 0;
    p->packIndex = 0;
    p->time = 0;
    p->scale = 1.0f;
    p->anim = 0;
    p->extraFromKey = -1;
    p->extraFrames = 0;
    p->trackEnabled = 0;
    Vfpu_Mat4Identity(&m);
    memcpy(&p->matrix, &m, sizeof(m));
    return mob;
}

void Mob_Delete(Mob *mob)
{
    if (mob) {
        if (mob->packs)
            Mem_FreeHeap3(mob->packs);
        if (!(mob->flags & MOB_SHARES_KEYS) && mob->keys)
            Mem_FreeHeap3(mob->keys);
        Mem_Free(mob);
    }
}

int Mob_GetFlags(Mob *mob)
{
    if (mob)
        return mob->flags;
    return 0;
}

typedef struct MobKeySample {
    union {
        int words[13];
        MobKey key;
    };
} MobKeySample;

MobKey *Mob_SampleTrack(Mob *mob, MobKey *key, MobAnim *anim, int track, int time, int unused)
{
    MobKey *from;
    MobKey *to;
    int fromOffset = 0;
    int toOffset = 0;
    MobKeySample mixed;
    if (!(track < anim->trackCount))
        return 0;
    if (((int *)mob->trackEnabled) && ((int *)mob->trackEnabled)[track] == 0)
        return 0;
    int end = Mob_GetTrackLength(mob, anim, track) << 8;
    time = end < time ? end : time;
    Mob_FindKeys(mob, anim, track, &from, &to, time, &fromOffset, &toOffset);
    if (!from)
        from = to;
    if (from && to) {
        int toTime = to->time + toOffset;
        int fromTime = from->time + fromOffset;
        float length = toTime - fromTime;
        if (length == 0.0f)
            length = 1.0f;
        length *= 256.0f;
        float elapsed = time - (fromTime << 8);
        if (anim->flags & MOB_ANIM_FULL_KEYS)
            Mob_LerpKey(mob, &mixed.key, from, to, length, elapsed);
        else
            Mob_LerpWideKey(mob, &mixed.key, from, to, length, elapsed);
        mixed.key.rotX = from->rotX + (to->rotX - from->rotX) / length * elapsed;
        mixed.key.rotY = (to->time + toOffset) << 8 == time ? to->rotY : from->rotY;
        if ((to->time + toOffset) << 8 == time) {
            mixed.key.drawOrder = to->drawOrder;
            mixed.key.imageIndex = to->imageIndex;
        } else {
            mixed.key.drawOrder = from->drawOrder;
            mixed.key.imageIndex = from->imageIndex;
        }
        if ((mob->flags & MOB_SCALED) && (track == 0 || track == 1 || track == 2)) {
            mixed.key.x *= mob->scale;
            mixed.key.y *= mob->scale;
        }
        if (mixed.key.x == key->x && mixed.key.y == key->y && mixed.key.scaleX == key->scaleX &&
            mixed.key.scaleY == key->scaleY && mixed.key.rotX == key->rotX && mixed.key.rotY == key->rotY &&
            mixed.key.rotZ == key->rotZ) {
            key->flags = mixed.key.flags | (key->flags & MOB_KEY_CHANGED);
            key->color.word = mixed.key.color.word;
            key->color2 = mixed.key.color2;
            key->drawOrder = mixed.key.drawOrder;
            key->imageIndex = mixed.key.imageIndex;
        } else {
            *(MobKeySample *)key = mixed;
            key->flags |= MOB_KEY_CHANGED;
        }
    } else {
        key->flags |= MOB_KEY_CHANGED;
    }
    return from;
}

inline Vec2A Sub2(const Vec2A &a, const LayoutCamera *camera)
{
    Vec2A r;
    r.x = a.x - camera->pos.x;
    r.y = a.y - camera->pos.y;
    return r;
}

int MobTask_Update(MobLayout *mobLayout, MobPart *mobPart)
{
    MobLayout *layout = ((MobLayout *)mobPart->images);
    if (mobPart->frame == -1)
        return 1;
    Mat4A a, b;
    MobKey *keys = ((MobKey *)layout->keys);
    char *mob = (*(char **)&mobPart->childOffsetY);
    Mat4A *mat = ((Mat4A *)&mobPart->mtx);
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (mobPart->flags & RENDER_TASK_USES_CAMERA) {
            Vec2A p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, ((LayoutCamera *)g_LayoutCamera));
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (((LayoutCamera *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&b, ((Mat4A *)&g_LayoutCameraMatrix), &b);
        }
        Mob_Update((Mob *)mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < layout->count; i++) {
        RenderTask *task = &((RenderTask *)layout->parts)[i];
        if (!(task->flags & RENDER_TASK_SHOWN))
            continue;
        Mat4A *parentMat;
        if (task->link != -1) {
            RenderTask *parent = &((RenderTask *)mobLayout->parts)[task->link];
            parentMat = ((Mat4A *)&parent->matrix);
            if (task->flags & RENDER_TASK_LINKED_FRAME)
                task->frame = parent->frame;
            if (keys)
                keys[i].flags |= MOB_KEY_CHANGED;
        } else {
            parentMat = 0;
        }
        RenderTask_BuildMatrix(layout, i, task, parentMat);
        if (mobPart->flags & RENDER_TASK_MOVES_MOB_PARTS) {
            Mat4A c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, ((Mat4A *)&task->matrix), 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(((Mat4A *)&task->matrix), &a, 0x40);
        }
        if (task->link != -1) {
            ((RenderTask *)mobLayout->parts)[task->link].position[0].base = a.m[12];
            ((RenderTask *)mobLayout->parts)[task->link].position[1].base = a.m[13];
            ((RenderTask *)mobLayout->parts)[task->link].position[2].base = a.m[14];
        }
    }
    mobPart->baseX = a.m[12];
    mobPart->baseY = a.m[13];
    mobPart->baseZ = a.m[14];
    return 1;
}
