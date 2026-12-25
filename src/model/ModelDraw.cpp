#include "game/chara_anim_paks_globals.h"
#include "game/color_anim_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_parts.h"
#include "game/palette.h"
#include "game/palette_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
void sceKernelDcacheWritebackRange(void *, int);
}

void Model_SetUvAnim(Model *t, int *v)
{
    t->uvAnim = v;
}

void Model_SetColorAnim(Model *t, int v)
{
    t->colorAnim = (void *)(v);
}

void Model_SetMaterialAnim(Model *t, MaterialAnim *v)
{
    t->materialAnim = (void *)(v);
}

int Model_FindMaterialIndex(Model *o, const char *name)
{
    int r = -1;
    int i;
    if (((ModelData *)o->data) && ((ModelData *)o->data)->materials) {
        for (i = 0; i < ((ModelData *)o->data)->materialCount; i++) {
            if (strcmp(((ModelData *)o->data)->materials[i].name, name) == 0) {
                r = i;
                break;
            }
        }
    }
    return r;
}

void Model_UpdateAnims(Model *o)
{
    if (!o->motionPaused)
        Model_UpdateMotion(o);
    if (o->uvAnim && !o->uvPaused) {
        o->uvTime += o->uvSpeed * o->uvSpeedScale;
        if (UvAnimData_GetLength((UvAnimData *)o->uvAnim) < o->uvTime)
            o->uvTime = 0.0f;
    }
    if (o->colorAnim && !o->colorPaused) {
        o->colorTime += o->colorSpeed * o->colorSpeedScale;
        if (ColorAnim_GetLength((ColorAnim *)o->colorAnim) < o->colorTime)
            o->colorTime = 0.0f;
    }
    Model_UpdateMaterialAnim(o);
}

void Model_UpdateTweens(Model *t)
{
    if (t->flags & 0x20) {
        Model_UpdateBoneTweens(t);
        Model_UpdateMaterialTweens(t);
    }
}

void Model_UpdateMaterialAnim(Model *o)
{
    float len;
    if (o->materialAnim && !o->materialPaused) {
        o->materialTime += o->materialSpeed * o->materialSpeedScale;
        len = MaterialAnim_GetLength((MaterialAnim *)o->materialAnim);
        if (len < o->materialTime) {
            if (!MaterialAnim_HasFlag((MaterialAnim *)o->materialAnim, (unsigned int)D_089BE5A8))
                len = 0.0f;
            o->materialTime = len;
        }
    }
}

void Model_Draw(Model *t)
{
    if (t->flags & 0x20)
        Model_DrawSorted(t);
    else
        Model_DrawMeshes(t);
}

void Model_CopyAnims(Model *d, Model *model2)
{
    memcpy(d->motions, model2->motions, 0x80);
    d->motionCount = model2->motionCount;
    d->uvAnim = model2->uvAnim;
    d->colorAnim = model2->colorAnim;
    d->materialAnim = model2->materialAnim;
}

int Model_FindTexture(void *o, int arg1)
{
    return Model_GetTexture((Model *)o, Model_FindTextureIndex((Model *)o, (const char *)arg1));
}

int Model_FindTextureLike(Model *model, const char *arg1)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model, arg1));
}

int Model_GetTexture(Model *o, int i)
{
    int r = 0;
    if (((ModelData *)o->data) && i >= 0 && i < ((ModelData *)o->data)->textureCount)
        r = (int)TexRef_GetTexture(&((TexRef *)o->textures)[i]);
    return r;
}

int Model_GetTextureAt(Model *o, int i)
{
    int r = 0;
    if (((ModelData *)o->data) && i >= 0 && i < ((ModelData *)o->data)->textureCount)
        r = (int)TexRef_GetTexture(&((TexRef *)o->textures)[i]);
    return r;
}

int Model_GetTextureCount(Model *o)
{
    int r = 0;
    if (((ModelData *)o->data))
        r = ((ModelData *)o->data)->textureCount;
    return r;
}

int Model_FindTextureIndexLike(Model *o, const char *s)
{
    int i, n;
    if (((struct ModelData *)o->data)) {
        n = ((struct ModelData *)o->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *e = &((struct ModelData *)o->data)->textures[i];
            if (e && strstr(e->name, s))
                return i;
        }
    }
    return -1;
}

int Model_FindTextureIndex(Model *o, const char *s)
{
    int i, n;
    if (((struct ModelData *)o->data)) {
        n = ((struct ModelData *)o->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *e = &((struct ModelData *)o->data)->textures[i];
            if (e && strcmp(e->name, s) == 0)
                return i;
        }
    }
    return -1;
}

void Model_ReplaceTexture(Model *o, char *s, TexRef *texRef)
{
    int i, j;
    if (((ModelData *)o->data) && s && texRef) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)o->data)->textures)[i].name, s)) {
                TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18), texRef->texture);
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}

void Model_RestoreTexture(Model *o, char *s)
{
    int i, j;
    if (((ModelData *)o->data)) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)o->data)->textures)[i].name, s) &&
                ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture) {
                if ((((ModelData *)o->data)->flags & 4) == 0) {
                    TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18),
                        ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture);
                } else {
                    void *p = ((ModelData *)o->data)->textureResources[i];
                    if (p)
                        TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18), p);
                    else
                        TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18),
                            ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture);
                }
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}

void Model_SetMaterialAlpha(Model *o, int i, unsigned char v)
{
    if (((ModelData *)o->data) && ((ModelMaterialCmds *)o->materials) && i >= 0 &&
        i < ((ModelData *)o->data)->materialCount)
        ((ModelMaterialCmds *)o->materials)[i].alpha = v;
}

void Model_SetMaterialAlphaByName(Model *o, int id, unsigned char v)
{
    Model_SetMaterialAlpha(o, Model_FindMaterialIndex(o, (const char *)id), v);
}

struct Holder {
    int c, b, i, size;

    Holder() {}

    Holder &Size(int s)
    {
        size = s;
        return *this;
    }

    Holder &Loop(int i_, int b_, int c_)
    {
        i = i_;
        b = b_;
        c = c_;
        return *this;
    }
};

inline void *Clear(int *q, unsigned size)
{
    int *a = q;
    unsigned n = size;
    return memset(a, 0, n);
}

void Model_CreateTextures(Model *s)
{
    Holder h;
    ModelData *m = ((ModelData *)s->data);
    if (m && !((int *)m->textureResources)) {
        int c;
        int *q;
        c = m->textureCount * 4;
        if (s->useTaggedHeap) {
            h.Size(c);
            int *p = (int *)Model_NewTaggedMemoryOrFail(s, c);
            m = ((ModelData *)s->data);
            c = h.size;
            m->textureResources = (void **)(p);
            m = ((ModelData *)s->data);
            q = ((int *)m->textureResources);
        } else {
            h.Size(c);
            int *p = (int *)Model_NewMemoryOrFail(s, c);
            m = ((ModelData *)s->data);
            c = h.size;
            m->textureResources = (void **)(p);
            m = ((ModelData *)s->data);
            q = ((int *)m->textureResources);
        }
        if (q) {
            Clear(q, c);
            m = ((ModelData *)s->data);
        }
        int i;
        int b;
        int r;
        i = 0;
        if (i < m->textureCount) {
            b = 0;
            c = 0;
            do {
                r = ((int)((ModelTexture *)((char *)m->textures + b))->texture);
                if (r && !*(int *)((char *)((int *)m->textureResources) + c)) {
                    h.Loop(i, b, c);
                    int v = (int)TexBank_CreateResource((Texture *)r);
                    m = ((ModelData *)s->data);
                    c = h.c;
                    *(int *)((char *)((int *)m->textureResources) + c) = v;
                    m = ((ModelData *)s->data);
                    b = h.b;
                    i = h.i;
                }
                i++;
                b += 0x30;
                c += 4;
            } while (i < m->textureCount);
        }
        m->flags |= 4;
    }
}

void Model_DeleteTextures(Model *s)
{
    int i;
    if (((ModelData *)s->data) && ((ModelData *)s->data)->textureResources) {
        for (i = 0; i < ((ModelData *)s->data)->textureCount; i++) {
            void *e = ((ModelData *)s->data)->textureResources[i];
            if (e) {
                TexBank_DeleteResource((Texture *)e);
                ((ModelData *)s->data)->textureResources[i] = 0;
            }
        }
        Model_FreeMemory(s, ((ModelData *)s->data)->textureResources);
        ((ModelData *)s->data)->textureResources = 0;
        ((ModelData *)s->data)->flags &= ~4;
    }
}

void Model_SetUvAnimSpeed(Model *o, float f)
{
    o->uvSpeedScale = f;
}

void Model_SetColorAnimSpeed(Model *o, float f)
{
    o->colorSpeedScale = f;
}

void Model_SetMaterialAnimSpeed(Model *o, float f)
{
    o->materialSpeedScale = f;
}

struct E24 {
    int a, b, c;
    void *palette;
    int d, e;
};

int Model_GetPaletteKind(Model *o, int i)
{
    int r = -1;
    E24 *e = (E24 *)Model_GetTextureAt(o, i);
    if (e)
        r = Palette_GetKind((Palette *)e->palette);
    return r;
}

int Model_GetPaletteFormat(Model *o, int i)
{
    int r = -1;
    E24 *e = (E24 *)Model_GetTextureAt(o, i);
    if (e)
        r = Palette_GetFormat((Palette *)e->palette);
    return r;
}

void Model_MakePaletteGray(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *e = (Texture *)Model_GetTexture(model, i);
        if (e && ((Palette *)e->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToGray(
                (void *)a, (void *)Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)e->palette)->colors));
        }
    }
}

void Model_MakePaletteSepia(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *e = (Texture *)Model_GetTexture(model, i);
        if (e && ((Palette *)e->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToSepia(a, Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)e->palette)->colors));
        }
    }
}

void Model_SetFog(Model *o, float a, float b, int c)
{
    o->fogNear = a;
    o->fogFar = b;
    o->fogColor = c;
}

int Model_GetTexCmdCount(Model *o, int i)
{
    int n = 0;
    int j = ((ModelData *)o->data)->materials[i].texture;
    if (j != -1)
        n = TexRef_GetClutCmdCount(&((TexRef *)o->textures)[j]) + 7;
    return n + 1;
}

typedef struct StateCmd {
    int op;
    int state;
    unsigned char on;
} StateCmd;

typedef struct FogCmd {
    int op;
    int color;
    float fogNear;
    float fogFar;
} FogCmd;

typedef struct CallCmd {
    int op;
    int list;
} CallCmd;

static inline void PutFog(float n, float f, int color)
{
    FogCmd *k = (FogCmd *)*g_RenderQueue;
    k->op = 4;
    k->color = color;
    k->fogNear = n;
    k->fogFar = f;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *k = (StateCmd *)*g_RenderQueue;
    k->op = 0xA;
    k->state = state;
    k->on = on;
    *g_RenderQueue += 0xC;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutCall(int list)
{
    CallCmd *k = (CallCmd *)*g_RenderQueue;
    k->op = 0x1E;
    k->list = list;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
}

void Model_DrawSorted(Model *o)
{
    int *c;
    if (!(o->flags & 0x8000) || !ModelClip_Draw(o)) {
        if (!(o->flags & 0x100))
            Model_UpdateDrawLists(o);
        if (!(o->flags & 0x18)) {
            Model_QueueDraw(o);
        } else if (o->alpha != 0xFF) {
            RenderQueue_Select(1);
            if (o->flags & 0x10000) {
                PutState(7, 1);
                PutFog(o->fogNear, o->fogFar, o->fogColor);
            }
            c = (int *)*g_RenderQueue;
            c[0] = 0x12;
            sceVfpuMemcpy((unsigned int *)(c + 4), (const unsigned int *)o->matrix.m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(((int)o->partBuffer));
            c = (int *)*g_RenderQueue;
            c[0] = 0x13;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(2, o->matrix.m);
            sceGuCallMode(0);
            sceGuCallList(o->partBuffer);
        }
    }
}

struct CmdBuf {
    unsigned int *cur;
};

void Model_QueueDraw(Model *a0)
{
    int i;
    unsigned int *p;
    RenderQueue_Select(1);
    p = ((CmdBuf *)g_RenderQueue)->cur;
    *p = 0x12;
    sceVfpuMemcpy(p + 4, (const unsigned int *)a0->matrix.m, 0x40);
    ((CmdBuf *)g_RenderQueue)->cur += 0x14;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
    sceGuSetMatrix(2, a0->matrix.m);
    sceGuCallMode(0);
    for (i = 0; i < ((ModelData *)a0->data)->meshCount; i++) {
        struct ModelMesh *sub = &((ModelData *)a0->data)->meshes[i];
        int j;
        int flag = 0;
        void *dl;
        for (j = 0; j < sub->count; j++) {
            struct MeshGroup *e = &sub->groups[j];
            if (e->material != -1 && (((ModelMaterialCmds *)a0->materials)[e->material].flags & 3)) {
                flag = 1;
                break;
            }
        }
        dl = ((void *)((ModelPartCmds *)a0->parts)[i].commands);
        if (flag) {
            unsigned int *q = ((CmdBuf *)g_RenderQueue)->cur;
            q[0] = 0x1E;
            q[1] = (unsigned int)dl;
            ((CmdBuf *)g_RenderQueue)->cur += 2;
            *((CmdBuf *)g_RenderQueue)->cur = 0;
        } else {
            sceGuCallList(dl);
        }
    }
    *((CmdBuf *)g_RenderQueue)->cur = 0x13;
    ((CmdBuf *)g_RenderQueue)->cur += 1;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

void Model_DrawLists(Model *o)
{
    int i;
    if (o->flags & 0x8000) {
        if (ModelClip_Draw(o))
            return;
    }
    if (!(o->flags & 0x100))
        Model_UpdateDrawLists(o);
    sceGuCallMode(0);
    if (!(o->flags & 0x18)) {
        for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
            sceGuCallList(((ModelPartCmds *)o->parts)[i].commands);
        }
    } else {
        sceGuSetMatrix(2, o->matrix.m);
        sceGuCallList(o->partBuffer);
    }
}

int Model_GetMaterialCmdCount(Model *o, int i)
{
    int j = ((struct ModelData *)o->data)->materials[i].texture;
    int n = 9;
    if (j != -1) {
        n = TexRef_GetClutCmdCount(&((struct TexRef *)o->textures)[j]) + 14;
        n += 2;
        return n + 1;
    }
    return n;
}

void Model_ReleaseDrawLists(Model *p0)
{
    if (!(((int)p0->materialBuffer) == 0)) {
        Mem_FreeHeap3(p0->materialBuffer);
        p0->materialBuffer = (void *)(0);
    }
    if (!(((int)p0->materials) == 0)) {
        Model_FreeMaterialTweens(p0);
        Mem_FreeHeap3(p0->materials);
        p0->materials = (void *)(0);
    }
    if (!(((int)p0->bones) == 0)) {
        Mem_FreeHeap3(p0->bones);
        p0->bones = (void *)(0);
    }
    if (!(((int)p0->boneBuffer) == 0)) {
        Mem_FreeHeap3(p0->boneBuffer);
        p0->boneBuffer = (void *)(0);
    }
    if (!(((int)p0->partBuffer) == 0)) {
        Mem_FreeHeap3(p0->partBuffer);
        p0->partBuffer = (void *)(0);
    }
    if (!(((int)p0->parts) == 0)) {
        Model_FreeBoneTweens(p0);
        Mem_FreeHeap3(p0->parts);
        p0->parts = (void *)(0);
    }
    p0->flags = (p0->flags & -33);
}

void Model_FreeBoneTweens(Model *s)
{
    if (((ModelPartCmds *)s->parts)) {
        if (((ModelData *)s->data)) {
            for (int i = 0; i < ((ModelData *)s->data)->meshCount; i++) {
                if (((ModelPartCmds *)s->parts)[i].tweens) {
                    Mem_Free(((ModelPartCmds *)s->parts)[i].tweens);
                    ((ModelPartCmds *)s->parts)[i].tweens = 0;
                }
            }
        }
        s->flags &= ~0x200;
    }
}

void Model_FreeMaterialTweens(Model *s)
{
    if (((ModelMaterialCmds *)s->materials)) {
        if (((ModelData *)s->data)) {
            for (int i = 0; i < ((ModelData *)s->data)->materialCount; i++) {
                if (((ModelMaterialCmds *)s->materials)[i].tween) {
                    Mem_Free(((ModelMaterialCmds *)s->materials)[i].tween);
                    ((ModelMaterialCmds *)s->materials)[i].tween = 0;
                }
            }
        }
        s->flags &= ~0x400;
    }
}

struct Node {
    int f0;
    char pad0[0xC];
    int positionMode;
    char pad1[0x3C];
    Pos3W position;
    int scaleMode;
    char pad2[0x3C];
    Pos3W scale;
    int rotationMode;
    char pad3[0x3C];
    Pos3W rotation;

    Node() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

Node *Model_GetBoneTween(Model *s, const char *name)
{
    Node *res = 0;
    int i;
    if (!((ModelPartCmds *)s->parts))
        return 0;
    for (i = 0; i < ((ModelData *)s->data)->meshCount; i++) {
        char buf[0x21];
        ModelMesh *e = &((ModelData *)s->data)->meshes[i];
        memset(buf, 0, 0x21);
        memcpy(buf, e->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((Node *)((ModelPartCmds *)s->parts)[i].tweens);
            break;
        }
    }
    if (i == ((ModelData *)s->data)->meshCount)
        return 0;
    if (!res) {
        if (s->useTaggedHeap) {
            ((ModelPartCmds *)s->parts)[i].tweens = (BoneTweens *)(new (1) Node);
        } else {
            ((ModelPartCmds *)s->parts)[i].tweens = (BoneTweens *)(new Node);
        }
        res = ((Node *)((ModelPartCmds *)s->parts)[i].tweens);
        res->f0 = 0;
        res->position = Pos3W(0.0f, 0.0f, 0.0f);
        res->positionMode = 0;
        res->rotation = Pos3W(0.0f, 0.0f, 0.0f);
        res->rotationMode = 0;
        res->scale = Pos3W(1.0f, 1.0f, 1.0f);
        res->scaleMode = 0;
    }
    return res;
}

void Model_StartBoneTween(Model *s, int a1, int idx, int a3, int a4, Vec3W *v1, Vec3W *v2, Vec3W *v3)
{
    struct BoneTween *slot = 0;
    struct BoneTweens *e;
    if (idx < 0 || idx >= 3)
        return;
    e = (BoneTweens *)Model_GetBoneTween(s, (const char *)a1);
    if (!e)
        return;
    switch (idx) {
    case 0:
        slot = &e->position;
        break;
    case 1:
        slot = &e->scale;
        break;
    case 2:
        slot = &e->rotation;
        break;
    }
    slot->mode = a3;
    slot->time = 0;
    slot->duration = a4;
    slot->from = *v1;
    slot->to = *v2;
    slot->step = *v3;
    slot->current = slot->from;
    s->flags |= 0x200;
}

typedef struct O {
    char p0[0x10];
    int a;
    int b;
    int c;
    char p1c[4];
    Vec2W d;
    Vec2W e;
    Vec2W f;
    Vec2W g;
    float s;
    float t;
    float u;
    float v;
} O;

void Model_StartUvTween(int p, int q, int a, int c, Vec2W *e, Vec2W *f, Vec2W *g, float s, float t, float u)
{
    O *o = (O *)Model_GetMaterialTween((Model *)p, (const char *)q);
    if (o) {
        o->a = a;
        o->b = 0;
        o->c = c;
        o->e = *e;
        o->f = *f;
        o->g = *g;
        o->d = o->e;
        o->s = s;
        o->t = t;
        o->u = u;
        o->v = s;
    }
}

struct S1;

struct S1 {
    char pad0[0x80];
    int mode;
    int time;
    int duration;
    int current;
    int from;
    int to;
    int step;
};

void Model_StartColorTween(int p0, int p1, int p2, int p3, int p4, int p5, int p6)
{
    S1 *r0 = (S1 *)Model_GetMaterialTween((Model *)p0, (const char *)p1);
    if (r0 == 0) {
        return;
    }
    r0->mode = p2;
    r0->time = 0;
    r0->duration = p3;
    r0->from = p4;
    r0->to = p5;
    r0->step = p6;
    r0->current = p4;
}

void Model_EnableMaterialTween(Model *o, const char *name)
{
    char buf[0x21];
    int i;
    int v = 0;
    for (i = 0; i < ((ModelData *)o->data)->materialCount; i++) {
        const char *src = ((ModelData *)o->data)->materials[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) {
            v = (int)(((ModelMaterialCmds *)o->materials)[i].tween);
            break;
        }
    }
    if (v)
        o->flags |= 0x400;
}

typedef unsigned int u32;

struct MatList {
    u32 *cmds;
    int f4;
};

struct Pack {
    ModelBoneSet *sets;
    int numSets;
    int size;
    u32 ****prims;
    MatList *mats;
};

union Bits {
    float f;
    u32 u;
};

#define CMD(op, v) ((u32)(op) << 24 | (v))
#define PUTF(p, op, v)                                                                                                 \
    {                                                                                                                  \
        Bits b;                                                                                                        \
        b.f = v;                                                                                                       \
        *p++ = b.u >> 8 | (op) << 24;                                                                                  \
    }
#define PUTM(p, op)                                                                                                    \
    PUTF(p, op, m.m[0][0])                                                                                             \
    PUTF(p, op, m.m[0][1])                                                                                             \
    PUTF(p, op, m.m[0][2])                                                                                             \
    PUTF(p, op, m.m[1][0])                                                                                             \
    PUTF(p, op, m.m[1][1]) PUTF(p, op, m.m[1][2]) PUTF(p, op, m.m[2][0]) PUTF(p, op, m.m[2][1]) PUTF(p, op, m.m[2][2]) \
        PUTF(p, op, m.m[3][0]) PUTF(p, op, m.m[3][1]) PUTF(p, op, m.m[3][2])
#define PUTADR(p, op, a)                                                                                               \
    {                                                                                                                  \
        *p++ = ((u32)(a) >> 24 & 0xF) << 16 | 0x10000000;                                                              \
        *p++ = ((u32)(a) & 0xFFFFFF) | (op) << 24;                                                                     \
    }
#define CALL(p, a) PUTADR(p, 0xA, a)

int Model_BuildDrawLists(Model *o)
{
    Pack *pack = ((Pack *)((ModelData *)o->data)->drawPack);
    int i, j, k;
    int cmdSize, size, partsSize;
    MeshGroup *sub;
    MeshBatch *prim = 0;
    u32 *p;
    o->flags |= 0x20;
    if (((ModelData *)o->data)->materialCount) {
        cmdSize = 0;
        if (((int)o->flags) & 0x100) {
            for (i = 0; i < ((ModelData *)o->data)->materialCount; i++)
                cmdSize += Model_GetTexCmdCount(o, i);
        } else {
            for (i = 0; i < ((ModelData *)o->data)->materialCount; i++)
                cmdSize += Model_GetMaterialCmdCount(o, i);
        }
        cmdSize *= 4;
        if (o->useTaggedHeap)
            o->materialBuffer = (void *)((u32 *)Heap3_NewArrayTagged(cmdSize, 1));
        else
            o->materialBuffer = (void *)((u32 *)Mem_NewArray(cmdSize));
        o->materialBufferSize = cmdSize;
        size = ((ModelData *)o->data)->materialCount * sizeof(ModelMaterialCmds);
        if (o->useTaggedHeap)
            o->materials = (void *)((ModelMaterialCmds *)Heap3_NewArrayTagged(size, 1));
        else
            o->materials = (void *)((ModelMaterialCmds *)Mem_NewArray(size));
        p = ((u32 *)o->materialBuffer);
        for (i = 0; i < ((ModelData *)o->data)->materialCount; i++) {
            ((ModelMaterialCmds *)o->materials)[i].commands = p;
            ((ModelMaterialCmds *)o->materials)[i].tween = (MaterialTween *)(0);
            ((ModelMaterialCmds *)o->materials)[i].flags = (((ModelData *)o->data)->materials[i].flags & 0x100) ? 2 : 0;
            if (((int)o->flags) & 0x100)
                p = (u32 *)Model_EmitTextureImage(o, (int)p, i);
            else
                p = Model_BuildMaterialCmd(o, p, i);
            *p++ = CMD(0xB, 0);
            ((ModelMaterialCmds *)o->materials)[i].alpha = 0xFF;
        }
        sceKernelDcacheWritebackRange(((ModelMaterialCmds *)o->materials), o->materialBufferSize);
    }
    o->boneCount = pack->numSets;
    o->boneBufferSize = pack->size;
    if (!(((int)o->flags) & 0x18)) {
        o->boneCount += ((ModelData *)o->data)->meshCount;
        o->boneBufferSize += (((ModelData *)o->data)->meshCount * 15 - ((ModelData *)o->data)->meshCount) * 4;
    }
    if (o->boneCount) {
        Mat44A m;
        Vfpu_Mat4Identity(&m);
        if (o->useTaggedHeap) {
            o->bones = (void *)((ModelBoneCmds *)Heap3_NewArrayTagged(o->boneCount * sizeof(ModelBoneCmds), 1));
            o->boneBuffer = (void *)((u32 *)Heap3_NewArrayTagged(o->boneBufferSize, 1));
        } else {
            o->bones = (void *)((ModelBoneCmds *)Mem_NewArray(o->boneCount * sizeof(ModelBoneCmds)));
            o->boneBuffer = (void *)((u32 *)Mem_NewArray(o->boneBufferSize));
        }
        for (i = 0; i < pack->numSets; i++)
            ((ModelBoneCmds *)o->bones)[i].type = 0;
        for (; i < o->boneCount; i++)
            ((ModelBoneCmds *)o->bones)[i].type = 1;
        u32 *p = ((u32 *)o->boneBuffer);
        for (i = 0; i < o->boneCount; i++) {
            ModelBoneCmds *bone = &((ModelBoneCmds *)o->bones)[i];
            bone->commands = p;
            switch (bone->type) {
            case 0:
                for (j = 0; j < pack->sets[i].count; j++) {
                    *p++ = 0xFF000000;
                    *p++ = 0x2A000000 | j * 12;
                    PUTM(p, 0x2B)
                }
                break;
            case 1:
                *p++ = 0x3A000000;
                PUTM(p, 0x3B)
                break;
            }
            *p++ = CMD(0xB, 0);
        }
        sceKernelDcacheWritebackRange(((u32 *)o->boneBuffer), o->boneBufferSize);
    }
    size = 0;
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)o->data)->meshes[i];
        size += 2;
        if (!(((int)o->flags) & 0x18))
            size += 2;
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)o->flags) & 0x100)
                    size += 2;
                else if (((int)o->flags) & 0x800)
                    size += 2;
                else {
                    size += 2;
                    size += 2;
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format)
                    size += 2;
                size += 2;
            }
        }
        if (!(((int)o->flags) & 0x18))
            size++;
    }
    if (((int)o->flags) & 0x18)
        size++;
    size = size * 4;
    o->partBufferSize = size;
    if (o->useTaggedHeap)
        o->partBuffer = (void *)((u32 *)Heap3_NewArrayTagged(size, 1));
    else
        o->partBuffer = (void *)((u32 *)Mem_NewArray(size));
    partsSize = ((ModelData *)o->data)->meshCount * sizeof(ModelPartCmds);
    if (o->useTaggedHeap)
        o->parts = (void *)((ModelPartCmds *)Heap3_NewArrayTagged(partsSize, 1));
    else
        o->parts = (void *)((ModelPartCmds *)Mem_NewArray(partsSize));
    p = ((u32 *)o->partBuffer);
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)o->data)->meshes[i];
        ((ModelPartCmds *)o->parts)[i].commands = p;
        ((ModelPartCmds *)o->parts)[i].flags = 0;
        ((ModelPartCmds *)o->parts)[i].tweens = (BoneTweens *)(0);
        PUTADR(p, 8, ((ModelPartCmds *)o->parts)[i].commands + 2)
        if (!(((int)o->flags) & 0x18))
            CALL(p, ((ModelBoneCmds *)o->bones)[i + pack->numSets].commands)
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)o->flags) & 0x100)
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                else if (((int)o->flags) & 0x800)
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                else {
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                    CALL(p, pack->mats[sub->material].cmds)
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format) {
                    for (int s = 0; s < pack->numSets; s++) {
                        ModelBoneSet *set = &pack->sets[s];
                        if (set->count == prim->format) {
                            int b;
                            for (b = 0; b < set->count; b++)
                                if (set->bones[b] != ((int *)prim->parameter)[b])
                                    break;
                            if (b == set->count) {
                                CALL(p, ((ModelBoneCmds *)o->bones)[s].commands)
                                break;
                            }
                        }
                    }
                }
                CALL(p, pack->prims[i][j][k])
            }
        }
        ((ModelPartCmds *)o->parts)[i].end = p;
        if (!(((int)o->flags) & 0x18))
            *p++ = CMD(0xB, 0);
    }
    if (((int)o->flags) & 0x18)
        *p++ = CMD(0xB, 0);
    sceKernelDcacheWritebackRange(((u32 *)o->partBuffer), o->partBufferSize);
    return 1;
}

struct Track {
    int f0, f4, f8, fC;
    BoneTween tw[3];
};

struct Bone {
    char pad0[0x24];
    int mtx;
    char pad28[0x10];
};

inline void Copy(Vec3WA &o, const Vec3Copy &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vec3Copy *pr = &r;
    Vfpu_Vec3Add(pr, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void AddTo(Vec3WA *o, const Vec3WA &d)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    Add(t, *o, d);
    *o = t;
}

inline void Scale(Mat44A *d, const Vec4A &s)
{
    Mat44A m;
    Vfpu_Mat4Identity(&m);
    m.m[0][0] = s.x;
    m.m[1][1] = s.y;
    m.m[2][2] = s.z;
    Vfpu_Mat4Mul(d, d, &m);
}

void Model_UpdateBoneTweens(Model *o)
{
    BoneTween *tw = 0;
    if (!(((int)o->flags) & 0x200))
        return;
    for (int i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        Bone *bone = &((Bone *)((ModelData *)o->data)->meshes)[i];
        Track *track = ((Track *)((ModelPartCmds *)o->parts)[i].tweens);
        if (!track)
            continue;
        int active = 0;
        for (int j = 0; j < 3; j++) {
            switch (j) {
            case 0:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[0];
                break;
            case 1:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[1];
                break;
            case 2:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[2];
                break;
            }
            if (tw->mode)
                switch (tw->mode) {
                case 1: {
                    tw->time++;
                    if (tw->time >= tw->duration)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 2: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 3: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t = d - t;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 4:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    if (tw->current.x <= tw->from.x)
                        tw->current.x += tw->to.x - tw->from.x;
                    if (tw->current.x > tw->to.x)
                        tw->current.x += tw->from.x - tw->to.x;
                    if (tw->current.y <= tw->from.y)
                        tw->current.y += tw->to.y - tw->from.y;
                    if (tw->current.y > tw->to.y)
                        tw->current.y += tw->from.y - tw->to.y;
                    if (tw->current.z <= tw->from.z)
                        tw->current.z += tw->to.z - tw->from.z;
                    if (tw->current.z > tw->to.z)
                        tw->current.z += tw->from.z - tw->to.z;
                    active = 1;
                    break;
                case 5:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    active = 1;
                    break;
                case 6: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                        tw->mode = 7;
                    }
                    active = 1;
                    break;
                }
                case 7: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->from);
                        tw->mode = 6;
                    }
                    active = 1;
                    break;
                }
                }
        }
        if (active) {
            Vec4A v;
            Vfpu_Mat4Identity(&(*(Mat44A **)&o->boneMatrices)[bone->mtx]);
            v.x = track->tw[1].current.x;
            v.y = track->tw[1].current.y;
            v.z = track->tw[1].current.z;
            v.w = 1.0f;
            Scale(&(*(Mat44A **)&o->boneMatrices)[bone->mtx], v);
            v.x = track->tw[2].current.x * 0.017453292f;
            v.y = track->tw[2].current.y * 0.017453292f;
            v.z = track->tw[2].current.z * 0.017453292f;
            v.w = 1.0f;
            sceVfpuMatrix4Rot(
                &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &v);
            v.x = track->tw[0].current.x;
            v.y = track->tw[0].current.y;
            v.z = track->tw[0].current.z;
            v.w = 1.0f;
            Vfpu_Mat4Translate(
                &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &v);
            Vfpu_Mat4Mul(&(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx],
                &(*(Mat44A **)&o->skinMatrices)[bone->mtx]);
        }
    }
}

int Model_EnableClip(Model *f)
{
    f->flags |= 0x8000;
    return 0;
}
