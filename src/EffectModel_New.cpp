#include "game/vec.h"
#include "game/effect_model.h"

struct Mat4V {
    Vec4 v[4];
};

extern "C" {
void *EffectHeap_New(int);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);
void *Model_Ctor(void *);
void Model_Relocate(void *);
void Model_CreateInstanceData(void *, unsigned char);
int sceKernelDcacheWritebackRange(const void *, unsigned);
extern const char D_08A1F760[1];
}

struct ModelBase {
    unsigned flags;
    void *data;
    char pad08[0x228];

    ModelBase() { Model_Ctor(this); }
};

struct Model : ModelBase {
    Vec4 v230;
    Mat4V m240;
    Vec3 v280;
    int size;

    Model() : v230(), m240(), v280() { flags |= 0x800; }
};

inline void *operator new(unsigned, void *p)
{
    return p;
}

inline Model *NewModel()
{
    Model *r = 0;
    void *p = Heap_NewOrFail(Heap_Get(3), sizeof(Model), 0x23, 0x10, D_08A1F760, 0x9D);
    if (p)
        r = new (p) Model;
    return r;
}

inline Model *NewTaggedModel()
{
    Model *r = 0;
    void *p = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(Model), 0x23, 0x10, D_08A1F760, 0x9E);
    if (p)
        r = new (p) Model;
    return r;
}

extern "C" EffectModel *EffectModel_New(EffectModel *effectModel, void *data, int size, unsigned char tagged)
{
    if (!effectModel) {
        effectModel = (EffectModel *)EffectHeap_New(0x14);
        effectModel->model = 0;
        effectModel->motion = 0;
        effectModel->uvAnim = 0;
        effectModel->visible = 0;
        effectModel->isClone = 0;
    }
    Model *m;
    if (tagged)
        m = NewTaggedModel();
    else
        m = NewModel();
    if (m) {
        m->flags |= 0x800;
        m->data = data;
        Model_Relocate(m);
        Model_CreateInstanceData(m, tagged);
        m->size = size;
        sceKernelDcacheWritebackRange(m->data, size);
        effectModel->model = m;
    }
    return effectModel;
}
