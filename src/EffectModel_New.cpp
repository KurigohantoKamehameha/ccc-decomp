#include "game/vec.h"

struct Mat4V { Vec4 v[4]; };
struct MeshData { int f0; };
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
struct ModelBase { unsigned flags; void *data; char pad08[0x228]; ModelBase() { Model_Ctor(this); } };
struct Model : ModelBase { Vec4 v230; Mat4V m240; Vec3 v280; int size; Model() : v230(), m240(), v280() { flags |= 0x800; } };
struct Handle { unsigned char f0; Model *model; void *f8; void *fC; unsigned char f10; };
inline void *operator new(unsigned, void *p) { return p; }
inline Model *NewModel() { Model *r = 0; void *p = Heap_NewOrFail(Heap_Get(3), sizeof(Model), 0x23, 0x10, D_08A1F760, 0x9D); if (p) r = new (p) Model; return r; }
inline Model *NewTaggedModel() { Model *r = 0; void *p = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(Model), 0x23, 0x10, D_08A1F760, 0x9E); if (p) r = new (p) Model; return r; }
extern "C" Handle *EffectModel_New(Handle *h, void *data, int size, unsigned char tagged) {
    if (!h) {
        h = (Handle *)EffectHeap_New(0x14);
        h->model = 0;
        h->f8 = 0;
        h->fC = 0;
        h->f0 = 0;
        h->f10 = 0;
    }
    Model *m;
    if (tagged) m = NewTaggedModel();
    else m = NewModel();
    if (m) {
        m->flags |= 0x800;
        m->data = data;
        Model_Relocate(m);
        Model_CreateInstanceData(m, tagged);
        m->size = size;
        sceKernelDcacheWritebackRange(m->data, size);
        h->model = m;
    }
    return h;
}
