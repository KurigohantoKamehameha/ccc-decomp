#include "game/effect_model.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_model_globals.h"
#include "game/file_buffer_globals.h"
#include "game/heap_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion.h"
#include "game/motion_funcs.h"
#include "game/psp_funcs.h"
#include "game/uv_anim_data.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
int sceKernelDcacheWritebackRange(const void *, unsigned);
int UvAnimData_GetMatrix(int, int, float *, float);
}

void EffectModel_Delete(EffectModel *effectModel)
{
    if (effectModel) {
        if (((struct UvAnimData *)effectModel->uvAnim)) {
            struct UvAnimData *uvAnimData = ((struct UvAnimData *)effectModel->uvAnim);
            uvAnimData->vtable = FileBuffer_vtable;
            if (uvAnimData->data) {
                uvAnimData->data = 0;
                uvAnimData->flags = 0;
            }
            UvAnimData_Dtor(uvAnimData, 0);
            Heap_FreeOrFail(Heap_Get(3), uvAnimData);
        }
        if (((struct Motion *)effectModel->motion)) {
            struct Motion *motion = ((struct Motion *)effectModel->motion);
            if (motion->data)
                motion->data = 0;
            Motion_Dtor(motion, 0);
            Heap_FreeOrFail(Heap_Get(3), motion);
        }
        struct Model *model = ((struct Model *)effectModel->model);
        if (model) {
            model->data = 0;
            Model_Dtor(model, 0);
            Heap_FreeOrFail(Heap_Get(3), model);
        }
        EffectHeap_Free(effectModel);
    }
}

struct Anim;

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct Anim {
    void *data;
    int index;
    int f08, f0C;

    Anim() { Motion_Ctor((Motion *)this); }
};

template <class T> struct R {
    T *p;

    R() {}

    R(T *q) { p = q; }
};

int EffectModel_AddMotion(EffectModel *effectModel, void *data, int unused, int *out)
{
    Anim *z = 0;
    R<Anim> r(z);
    Anim *a = (Anim *)Heap_NewOrFail(Heap_Get(3), 0x10, 0x24, 0x10, D_08A1F760, 0x9D);
    {
        Anim *c = r.p;
        if (a) {
            Motion_Ctor((Motion *)a);
            c = a;
        }
        a = c;
    }
    if (a && data) {
        a->data = data;
        Motion_Relocate((Motion *)a);
        a->index = 0;
        if (out)
            *out = a->index;
        effectModel->motion = a;
        return 1;
    }
    return 0;
}

struct T {
    T() { UvAnimData_Ctor(this); }

    char p[0x1C];
    int data;
    int index;
    char q[0xC];
};

template <class X> struct AddTexAnimR {
    X *p;

    AddTexAnimR() {}

    AddTexAnimR(X *q) : p(q) {}
};

bool EffectModel_AddTexAnim(EffectModel *effectModel, int id, int unused, int *out, bool hi)
{
    AddTexAnimR<T> ra;
    AddTexAnimR<T> rb;
    if (hi) {
        T *z = 0;
        rb.p = z;
        void *m = Heap_NewTaggedOrFail(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9E);
        T *res = rb.p;
        if (m)
            res = new (m) T;
        effectModel->uvAnim = (void *)res;
    } else {
        T *z = 0;
        ra.p = z;
        void *m = Heap_NewOrFail(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9D);
        T *res = ra.p;
        if (m)
            res = new (m) T;
        effectModel->uvAnim = (void *)res;
    }
    if (((T *)effectModel->uvAnim) && id) {
        ((T *)effectModel->uvAnim)->data = id;
        UvAnimData_Relocate((UvAnimData *)((T *)effectModel->uvAnim));
        ((T *)effectModel->uvAnim)->index = 1;
        Model_SetUvAnim((Model *)effectModel->model, (int *)((T *)effectModel->uvAnim));
        if (out)
            *out = ((T *)effectModel->uvAnim)->index;
        return true;
    }
    return 0;
}

struct Mat4V {
    Vec4 v[4];
};

struct ModelBase {
    unsigned flags;
    void *data;
    char pad08[0x228];

    ModelBase() { Model_Ctor(this); }
};

struct CloneModel : ModelBase {
    Vec4 v230;
    Mat4V m240;
    Vec3 v280;
    int size;

    CloneModel() : v230(), m240(), v280() { flags |= 0x800; }
};

struct CloneAnim {
    void *data;
    int index;
    int p[2];

    CloneAnim() { Motion_Ctor((Motion *)this); }
};

struct Mot {
    char p0[0x1C];
    void *data;
    int index;
    char p24[0xC];

    Mot() { UvAnimData_Ctor(this); }
};

template <class T> inline T *New(int tag)
{
    T *r = 0;
    void *p = Heap_NewOrFail(Heap_Get(3), sizeof(T), tag, 0x10, D_08A1F760, 0x9D);
    if (p)
        r = new (p) T;
    return r;
}

EffectModel *EffectModel_Clone(EffectModel *src)
{
    EffectModel *model = (EffectModel *)EffectHeap_New(0x14);
    CloneModel *base = ((CloneModel *)src->model);
    CloneModel *cloneModel = New<CloneModel>(0x23);
    Model_InitFrom((Model *)cloneModel, (Model *)base, 0, 0);
    int size = base->size;
    sceKernelDcacheWritebackRange(cloneModel->data, size);
    model->model = (void *)cloneModel;
    model->isClone = 1;
    if (((CloneAnim *)src->motion)) {
        CloneAnim *anim = New<CloneAnim>(0x24);
        anim->data = ((CloneAnim *)src->motion)->data;
        int id = ((CloneAnim *)src->motion)->index;
        anim->index = id;
        model->motion = (void *)anim;
        EffectModel_StartMotion(model, id);
    } else
        model->motion = (void *)0;
    if (((Mot *)src->uvAnim)) {
        Mot *motion = New<Mot>(0x25);
        motion->data = ((Mot *)src->uvAnim)->data;
        motion->index = ((Mot *)src->uvAnim)->index;
        model->uvAnim = (void *)motion;
        Model_SetUvAnim((Model *)((CloneModel *)model->model), (int *)((Mot *)src->uvAnim));
    } else
        model->uvAnim = (void *)0;
    return model;
}

void EffectModel_ClearVisible(EffectModel *effectModel)
{
    effectModel->visible = 0;
}

void EffectModel_SetVisible(EffectModel *effectModel, unsigned char x)
{
    effectModel->visible = x;
}

void EffectModel_SetScale(EffectModel *effectModel, float x, float y, float z)
{
    struct Model *model = ((struct Model *)effectModel->model);
    model->position.x = x;
    model->position.y = y;
    model->position.z = z;
}

void EffectModel_SetPosition(EffectModel *effectModel, Vec3 *p1)
{
    sceVfpuMemcpy((unsigned int *)(((int)effectModel->model) + 640), (const unsigned int *)p1, 0xC);
}

void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *p1)
{
    sceVfpuMemcpy((unsigned int *)(((int)effectModel->model) + 576), (const unsigned int *)p1, 0x40);
}

void EffectModel_StartMotion(EffectModel *effectModel, int arg1)
{
    Model_ClearMotions((Model *)effectModel->model);
    Model_AddMotion((Model *)effectModel->model, (Motion *)effectModel->motion);
    Model_PlayMotion((Model *)effectModel->model, 0, 0, 0x1, 0x1, 0.0f);
}

struct P {
    unsigned int f0;
    int data;
    char p8[8];
    char translation[0x30];
    char world[0x200];
    struct Mat4 rotation;
    float scaleX, scaleY, scaleZ;
};

void EffectModel_UpdateMatrix(EffectModel *effectModel)
{
    struct P *p;
    struct Mat4 m;
    if (!effectModel)
        return;
    p = (P *)effectModel->model;
    if (!p->data)
        return;
    Vfpu_Mat4Identity(&m);
    Mat4_ScaleRow0(&m, &m, p->scaleX);
    Mat4_ScaleRow1(&m, &m, p->scaleY);
    Mat4_ScaleRow2(&m, &m, p->scaleZ);
    Vfpu_Mat4Mul(&m, &p->rotation, &m);
    m.m[12] = 0;
    m.m[13] = 0;
    m.m[14] = 0;
    m.m[15] = 1.0f;
    Vfpu_Mat4Translate(p->world, &m, p->translation);
    Model_UpdateTweens((Model *)p);
    Model_UpdateAnims((Model *)p);
}

void EffectModel_Draw(EffectModel *effectModel)
{
    if (effectModel->visible) {
        Model *model = (Model *)effectModel->model;
        int st = (int)sceGuGetAllStatus();
        float m[16];
        if (model->alpha / 255.0f == 1.0f) {
            sceGuEnable(1);
            sceGuDepthMask(0);
        }
        sceGuDisable(6);
        sceGuDisable(7);
        sceGuEnable(10);
        if (model->uvAnim) {
            if (UvAnimData_GetMatrix((int)model->uvAnim, 0, m, model->uvTime))
                sceGuTexOffset(-m[12], m[13]);
            else
                sceGuTexOffset(0.0f, 0.0f);
        } else {
            sceGuTexOffset(0.0f, 0.0f);
        }
        sceGuTexFilter(1, 1);
        Model_DrawLists(model);
        sceGuDisable(10);
        sceGuSetAllStatus((void *)st);
        sceGuDepthMask(1);
    }
}

void EffectModel_SetSpeed(EffectModel *effectModel, float x0, float arg2)
{
    if (effectModel == 0) {
        return;
    }
    ((Model *)effectModel->model)->speed = (x0 * 2.0f);
    ((Model *)effectModel->model)->uvSpeed = (x0 * 2.0f);
    ((Model *)effectModel->model)->materialSpeed = (x0 * 2.0f);
}

void EffectModel_SetAlpha(EffectModel *effectModel, float v)
{
    if (effectModel) {
        struct Model *model = ((struct Model *)effectModel->model);
        model->flags |= 0x40;
        model->alpha = (int)(v * 255.0f);
    }
}

void EffectModel_SetColor(EffectModel *effectModel, int v)
{
    if (effectModel) {
        struct Model *model = ((struct Model *)effectModel->model);
        model->color = v;
        model->flags |= 0x80;
    }
}

void EffectModel_Prepare(EffectModel *effectModel)
{
    if (!(effectModel == 0)) {
        if (!(((int)effectModel->model) == 0)) {
            Model_Relocate((Model *)effectModel->model);
        }
        if (!(((int)effectModel->motion) == 0)) {
            Motion_Relocate((Motion *)effectModel->motion);
        }
        if (!(((int)effectModel->uvAnim) == 0)) {
            UvAnimData_Relocate((UvAnimData *)effectModel->uvAnim);
        }
    }
}

static inline void sa(struct EffectModel *model, unsigned char v)
{
    ((struct Model *)model->model)->motionPaused = v;
}

static inline void sb(struct EffectModel *model, unsigned char v)
{
    ((struct Model *)model->model)->uvPaused = v;
}

static inline void sc(struct EffectModel *model, unsigned char v)
{
    ((struct Model *)model->model)->colorPaused = v;
}

static inline void sd(struct EffectModel *model, unsigned char v)
{
    ((struct Model *)model->model)->materialPaused = v;
}

void EffectModel_SetFlag(EffectModel *effectModel, unsigned char v)
{
    sa(effectModel, v);
    sb(effectModel, v);
    sc(effectModel, v);
    sd(effectModel, v);
}
