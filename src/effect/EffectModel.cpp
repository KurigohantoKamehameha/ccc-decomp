#include "game/ref.h"
#include "game/addr.h"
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
#include "game/new_size.h"
#include "game/psp_funcs.h"
#include "game/uv_anim_data.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"

struct Mat4V {
    Vec4 v[4];
};

struct ModelBase {
    unsigned flags;
    REF(void) data;
    char pad08[0x228];

    ModelBase() { Model_Ctor(this); }
};

struct EffectModelObj : ModelBase {
    Vec4 v230;
    Mat4V m240;
    Vec3 v280;
    int size;

    EffectModelObj() : v230(), m240(), v280() { flags |= MODEL_NO_PACK_MATERIALS; }
};

inline void *operator new(NewSize, void *p)
{
    return p;
}

inline EffectModelObj *NewModel()
{
    EffectModelObj *model = 0;
    void *mem = Heap_NewOrFail(Heap_Get(HEAP_GAME), sizeof(EffectModelObj), 0x23, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9D);
    if (mem)
        model = new (mem) EffectModelObj;
    return model;
}

inline EffectModelObj *NewTaggedModel()
{
    EffectModelObj *model = 0;
    void *mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), sizeof(EffectModelObj), 0x23, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9E);
    if (mem)
        model = new (mem) EffectModelObj;
    return model;
}

EffectModel *EffectModel_New(EffectModel *effectModel, void *data, int size, int taggedArg)
{
    unsigned char tagged = taggedArg;
    if (!effectModel) {
        effectModel = (EffectModel *)EffectHeap_New(0x14);
        effectModel->model = 0;
        effectModel->motion = 0;
        effectModel->uvAnim = 0;
        effectModel->visible = 0;
        effectModel->isClone = 0;
    }
    EffectModelObj *model;
    if (tagged)
        model = NewTaggedModel();
    else
        model = NewModel();
    if (model) {
        model->flags |= MODEL_NO_PACK_MATERIALS;
        model->data = data;
        Model_Relocate((Model *)model);
        Model_CreateInstanceData((Model *)model, tagged);
        model->size = size;
        sceKernelDcacheWritebackRange(model->data, size);
        effectModel->model = model;
    }
    return effectModel;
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
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), uvAnimData);
        }
        if (((struct Motion *)effectModel->motion)) {
            struct Motion *motion = ((struct Motion *)effectModel->motion);
            if (motion->data)
                motion->data = 0;
            Motion_Dtor(motion, 0);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), motion);
        }
        struct Model *model = ((struct Model *)effectModel->model);
        if (model) {
            model->data = 0;
            Model_Dtor(model, 0);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), model);
        }
        EffectHeap_Free(effectModel);
    }
}

struct Anim;

struct Anim {
    REF(void) data;
    int index;
    int f08, f0C;

    Anim() { Motion_Ctor((Motion *)this); }
};

template <class T> struct R {
    REF(T) p;

    R() {}

    R(T *q) { p = q; }
};

int EffectModel_AddMotion(EffectModel *effectModel, void *data, int unused, int *out)
{
    Anim *initial = 0;
    R<Anim> holder(initial);
    Anim *anim = (Anim *)Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x10, 0x24, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9D);
    {
        Anim *result = holder.p;
        if (anim) {
            Motion_Ctor((Motion *)anim);
            result = anim;
        }
        anim = result;
    }
    if (anim && data) {
        anim->data = data;
        Motion_Relocate((Motion *)anim);
        anim->index = 0;
        if (out)
            *out = anim->index;
        effectModel->motion = anim;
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
    REF(X) p;

    AddTexAnimR() {}

    AddTexAnimR(X *q) : p(q) {}
};

bool EffectModel_AddTexAnim(EffectModel *effectModel, Addr id, int unused, int *out, int taggedArg)
{
    unsigned char tagged = taggedArg;
    AddTexAnimR<T> ra;
    AddTexAnimR<T> rb;
    if (tagged) {
        T *z = 0;
        rb.p = z;
        void *mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), 0x30, 0x25, 16,
            "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9E);
        T *texAnim = rb.p;
        if (mem)
            texAnim = new (mem) T;
        effectModel->uvAnim = (void *)texAnim;
    } else {
        T *z = 0;
        ra.p = z;
        void *mem = Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x30, 0x25, 16,
            "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9D);
        T *texAnim = ra.p;
        if (mem)
            texAnim = new (mem) T;
        effectModel->uvAnim = (void *)texAnim;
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

struct CloneModel : ModelBase {
    Vec4 v230;
    Mat4V m240;
    Vec3 v280;
    int size;

    CloneModel() : v230(), m240(), v280() { flags |= MODEL_NO_PACK_MATERIALS; }
};

struct CloneAnim {
    REF(void) data;
    int index;
    int p[2];

    CloneAnim() { Motion_Ctor((Motion *)this); }
};

struct Mot {
    char p0[0x1C];
    REF(void) data;
    int index;
    char p24[0xC];

    Mot() { UvAnimData_Ctor(this); }
};

template <class T> inline T *New(int tag)
{
    T *r = 0;
    void *p = Heap_NewOrFail(Heap_Get(HEAP_GAME), sizeof(T), tag, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9D);
    if (p)
        r = new (p) T;
    return r;
}

EffectModel *EffectModel_Clone(EffectModel *source)
{
    EffectModel *clone = (EffectModel *)EffectHeap_New(0x14);
    CloneModel *base = ((CloneModel *)source->model);
    CloneModel *cloneModel = New<CloneModel>(0x23);
    Model_InitFrom((Model *)cloneModel, (Model *)base, 0, 0);
    int size = base->size;
    sceKernelDcacheWritebackRange(cloneModel->data, size);
    clone->model = (void *)cloneModel;
    clone->isClone = 1;
    if (((CloneAnim *)source->motion)) {
        CloneAnim *anim = New<CloneAnim>(0x24);
        anim->data = ((CloneAnim *)source->motion)->data;
        int motionIndex = ((CloneAnim *)source->motion)->index;
        anim->index = motionIndex;
        clone->motion = (void *)anim;
        EffectModel_StartMotion(clone, motionIndex);
    } else
        clone->motion = (void *)0;
    if (((Mot *)source->uvAnim)) {
        Mot *motion = New<Mot>(0x25);
        motion->data = ((Mot *)source->uvAnim)->data;
        motion->index = ((Mot *)source->uvAnim)->index;
        clone->uvAnim = (void *)motion;
        Model_SetUvAnim((Model *)((CloneModel *)clone->model), (int *)((Mot *)source->uvAnim));
    } else
        clone->uvAnim = (void *)0;
    return clone;
}

void EffectModel_ClearVisible(EffectModel *effectModel)
{
    effectModel->visible = 0;
}

void EffectModel_SetVisible(EffectModel *effectModel, unsigned char visible)
{
    effectModel->visible = visible;
}

void EffectModel_SetPosition(EffectModel *effectModel, float x, float y, float z)
{
    struct Model *model = ((struct Model *)effectModel->model);
    model->position.x = x;
    model->position.y = y;
    model->position.z = z;
}

void EffectModel_SetScale(EffectModel *effectModel, Vec3 *scale)
{
    sceVfpuMemcpy((unsigned int *)&((EffectModelData *)effectModel->model)->scale, (const unsigned int *)scale, 0xC);
}

void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *rotation)
{
    sceVfpuMemcpy(
        (unsigned int *)&((EffectModelData *)effectModel->model)->rotation, (const unsigned int *)rotation, 0x40);
}

void EffectModel_StartMotion(EffectModel *effectModel, int arg1)
{
    Model_ClearMotions((Model *)effectModel->model);
    Model_AddMotion((Model *)effectModel->model, (Motion *)effectModel->motion);
    Model_PlayMotion((Model *)effectModel->model, 0, 0, 0x1, 0x1, 0.0f);
}

void EffectModel_UpdateMatrix(EffectModel *effectModel)
{
    EffectModelData *model;
    struct Mat4 matrix;
    if (!effectModel)
        return;
    model = (EffectModelData *)effectModel->model;
    if (!model->model.data)
        return;
    Vfpu_Mat4Identity(&matrix);
    Mat4_ScaleRow0(&matrix, (Vec4A *)&matrix, model->scale.x);
    Mat4_ScaleRow1(&matrix, &matrix, model->scale.y);
    Mat4_ScaleRow2(&matrix, &matrix, model->scale.z);
    Vfpu_Mat4Mul(&matrix, &model->rotation, &matrix);
    matrix.m[12] = 0;
    matrix.m[13] = 0;
    matrix.m[14] = 0;
    matrix.m[15] = 1.0f;
    Vfpu_Mat4Translate(&model->model.matrix, &matrix, &model->model.position);
    Model_UpdateTweens(&model->model);
    Model_UpdateAnims(&model->model);
}

void EffectModel_Draw(EffectModel *effectModel)
{
    if (effectModel->visible) {
        Model *model = (Model *)effectModel->model;
        Addr status = (Addr)sceGuGetAllStatus();
        float matrix[16];
        if (model->alpha / 255.0f == 1.0f) {
            sceGuEnable(GU_DEPTH_TEST);
            sceGuDepthMask(0);
        }
        sceGuDisable(GU_DITHER);
        sceGuDisable(GU_FOG);
        sceGuEnable(GU_LIGHTING);
        if (model->uvAnim) {
            if (UvAnimData_GetMatrix((UvAnimData *)model->uvAnim, 0, (Mat44 *)matrix, model->uvTime))
                sceGuTexOffset(-matrix[12], matrix[13]);
            else
                sceGuTexOffset(0.0f, 0.0f);
        } else {
            sceGuTexOffset(0.0f, 0.0f);
        }
        sceGuTexFilter(GU_LINEAR, GU_LINEAR);
        Model_DrawLists(model);
        sceGuDisable(GU_LIGHTING);
        sceGuSetAllStatus((void *)status);
        sceGuDepthMask(1);
    }
}

void EffectModel_SetSpeed(EffectModel *effectModel, int unused, float speed)
{
    if (effectModel == 0) {
        return;
    }
    ((Model *)effectModel->model)->speed = (speed * 2.0f);
    ((Model *)effectModel->model)->uvSpeed = (speed * 2.0f);
    ((Model *)effectModel->model)->materialSpeed = (speed * 2.0f);
}

void EffectModel_SetAlpha(EffectModel *effectModel, float alpha)
{
    if (effectModel) {
        struct Model *model = ((struct Model *)effectModel->model);
        model->flags |= MODEL_ALPHA_SET;
        model->alpha = (int)(alpha * 255.0f);
    }
}

void EffectModel_SetColor(EffectModel *effectModel, int color)
{
    if (effectModel) {
        struct Model *model = ((struct Model *)effectModel->model);
        model->color = color;
        model->flags |= MODEL_COLOR_SET;
    }
}

void EffectModel_Prepare(EffectModel *effectModel)
{
    if (!(effectModel == 0)) {
        if (!(((Addr)effectModel->model) == 0)) {
            Model_Relocate((Model *)effectModel->model);
        }
        if (!(((Addr)effectModel->motion) == 0)) {
            Motion_Relocate((Motion *)effectModel->motion);
        }
        if (!(((Addr)effectModel->uvAnim) == 0)) {
            UvAnimData_Relocate((UvAnimData *)effectModel->uvAnim);
        }
    }
}

static inline void PauseMotion(struct EffectModel *model, unsigned char paused)
{
    ((struct Model *)model->model)->motionPaused = paused;
}

static inline void PauseUv(struct EffectModel *model, unsigned char paused)
{
    ((struct Model *)model->model)->uvPaused = paused;
}

static inline void PauseColor(struct EffectModel *model, unsigned char paused)
{
    ((struct Model *)model->model)->colorPaused = paused;
}

static inline void PauseMaterial(struct EffectModel *model, unsigned char paused)
{
    ((struct Model *)model->model)->materialPaused = paused;
}

void EffectModel_SetPaused(EffectModel *effectModel, unsigned char paused)
{
    PauseMotion(effectModel, paused);
    PauseUv(effectModel, paused);
    PauseColor(effectModel, paused);
    PauseMaterial(effectModel, paused);
}
