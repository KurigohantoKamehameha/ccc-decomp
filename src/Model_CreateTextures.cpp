#include "game/model.h"

struct TexEntry { char pad0[0x20]; int f20; char pad24[0xC]; };
struct ModelData { int f0, f4; int texCount; TexEntry *tex; char pad10[0x38]; int flags; int f4C; int *resources; };

extern "C" {
int *Model_NewTaggedMemoryOrFail(Model *, int);
int *Model_NewMemoryOrFail(Model *, int);
void *memset(void *, int, unsigned);
int TexBank_CreateResource(int);
}
struct Holder {
    int c, b, i, size;
    Holder() {}
    Holder &Size(int s) { size = s; return *this; }
    Holder &Loop(int i_, int b_, int c_) { i = i_; b = b_; c = c_; return *this; }
};
inline void *Clear(int *q, unsigned size)
{
    int *a = q;
    unsigned n = size;
    return memset(a, 0, n);
}
extern "C" void Model_CreateTextures(Model *s)
{
    Holder h;
    ModelData *m = ((ModelData *)s->data);
    if (m && !m->resources) {
        int c;
        int *q;
        c = m->texCount * 4;
        if (s->useTaggedHeap) {
            h.Size(c);
            int *p = Model_NewTaggedMemoryOrFail(s, c);
            m = ((ModelData *)s->data);
            c = h.size;
            m->resources = p;
            m = ((ModelData *)s->data);
            q = m->resources;
        } else {
            h.Size(c);
            int *p = Model_NewMemoryOrFail(s, c);
            m = ((ModelData *)s->data);
            c = h.size;
            m->resources = p;
            m = ((ModelData *)s->data);
            q = m->resources;
        }
        if (q) {
            Clear(q, c);
            m = ((ModelData *)s->data);
        }
        int i;
        int b;
        int r;
        i = 0;
        if (i < m->texCount) {
            b = 0;
            c = 0;
            do {
                r = ((TexEntry *)((char *)m->tex + b))->f20;
                if (r && !*(int *)((char *)m->resources + c)) {
                    h.Loop(i, b, c);
                    int v = TexBank_CreateResource(r);
                    m = ((ModelData *)s->data);
                    c = h.c;
                    *(int *)((char *)m->resources + c) = v;
                    m = ((ModelData *)s->data);
                    b = h.b;
                    i = h.i;
                }
                i++;
                b += 0x30;
                c += 4;
            } while (i < m->texCount);
        }
        m->flags |= 4;
    }
}
