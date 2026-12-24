#include "game/effect_model.h"
#include "game/vec.h"

struct Mat4V {
    Vec4 v[4];
};

extern "C" {
void *EffectHeap_New(int);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Model_Ctor(void *);
void *Motion_Ctor(void *);
void *UvAnimData_Ctor(void *);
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

struct Anim {
    void *data;
    int index;
    int p[2];

    Anim() { Motion_Ctor(this); }
};

struct Mot {
    char p0[0x1C];
    void *data;
    int index;
    char p24[0xC];

    Mot() { UvAnimData_Ctor(this); }
};

extern "C" {
void Model_InitFrom(Model *, Model *, unsigned, unsigned char);
int EffectModel_StartMotion(EffectModel *, int);
int Model_SetUvAnim(Model *, Mot *);
}

inline void *operator new(unsigned, void *p)
{
    return p;
}

template <class T> inline T *New(int tag)
{
    T *r = 0;
    void *p = Heap_NewOrFail(Heap_Get(3), sizeof(T), tag, 0x10, D_08A1F760, 0x9D);
    if (p)
        r = new (p) T;
    return r;
}

extern "C" EffectModel *EffectModel_Clone(EffectModel *src)
{
    EffectModel *h = (EffectModel *)EffectHeap_New(0x14);
    Model *base = ((Model *)src->model);
    Model *m = New<Model>(0x23);
    Model_InitFrom(m, base, 0, 0);
    int size = base->size;
    sceKernelDcacheWritebackRange(m->data, size);
    h->model = (void *)m;
    h->isClone = 1;
    if (((Anim *)src->motion)) {
        Anim *a = New<Anim>(0x24);
        a->data = ((Anim *)src->motion)->data;
        int id = ((Anim *)src->motion)->index;
        a->index = id;
        h->motion = (void *)a;
        EffectModel_StartMotion(h, id);
    } else
        h->motion = (void *)0;
    if (((Mot *)src->uvAnim)) {
        Mot *a = New<Mot>(0x25);
        a->data = ((Mot *)src->uvAnim)->data;
        a->index = ((Mot *)src->uvAnim)->index;
        h->uvAnim = (void *)a;
        Model_SetUvAnim(((Model *)h->model), ((Mot *)src->uvAnim));
    } else
        h->uvAnim = (void *)0;
    return h;
}
