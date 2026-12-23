struct Vec4 { float x, y, z, w; }; struct Mat4 { Vec4 v[4]; }; struct Vec3 { float x, y, z; };
extern "C" {
void *func_089479AC(int);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *func_088FB184(void *);
void *func_0890776C(void *);
void *func_0890AC1C(void *);
int sceKernelDcacheWritebackRange(const void *, unsigned);
extern const char D_08A1F760[1];
}
struct ModelBase { unsigned flags; void *data; char pad08[0x228]; ModelBase() { func_088FB184(this); } };
struct Model : ModelBase { Vec4 v230; Mat4 m240; Vec3 v280; int size; Model() : v230(), m240(), v280() { flags |= 0x800; } };
struct Anim { void *f0; int f4; int p[2]; Anim() { func_0890776C(this); } };
struct Mot { char p0[0x1C]; void *f1C; int f20; char p24[0xC]; Mot() { func_0890AC1C(this); } };
struct Handle { unsigned char f0; Model *model; Anim *anim; Mot *mot; unsigned char f10; };
extern "C" {
void func_088FD4DC(Model *, Model *, unsigned, unsigned char);
int func_08948358(Handle *, int);
int func_088FB5A0(Model *, Mot *);
}
inline void *operator new(unsigned, void *p) { return p; }
template<class T> inline T *New(int tag) { T *r = 0; void *p = Heap_NewOrFail(Heap_Get(3), sizeof(T), tag, 0x10, D_08A1F760, 0x9D); if (p) r = new (p) T; return r; }
extern "C" Handle *func_089480A4(Handle *src) {
    Handle *h = (Handle *)func_089479AC(0x14);
    Model *base = src->model;
    Model *m = New<Model>(0x23);
    func_088FD4DC(m, base, 0, 0);
    int size = base->size; sceKernelDcacheWritebackRange(m->data, size);
    h->model = m;
    h->f10 = 1;
    if (src->anim) {
        Anim *a = New<Anim>(0x24);
        a->f0 = src->anim->f0;
        int id = src->anim->f4;
        a->f4 = id;
        h->anim = a;
        func_08948358(h, id);
    } else h->anim = 0;
    if (src->mot) {
        Mot *a = New<Mot>(0x25);
        a->f1C = src->mot->f1C;
        a->f20 = src->mot->f20;
        h->mot = a;
        func_088FB5A0(h->model, src->mot);
    } else h->mot = 0;
    return h;
}
