#include "game/model_data.h"
#include "game/model.h"

extern "C" {
int *Model_NewTaggedMemoryOrFail(Model *, int);
int *Model_NewMemoryOrFail(Model *, int);
void *memset(void *, int, unsigned);
int TexBank_CreateResource(int);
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

extern "C" void Model_CreateTextures(Model *s)
{
    Holder h;
    ModelData *m = ((ModelData *)s->data);
    if (m && !((int *)m->textureResources)) {
        int c;
        int *q;
        c = m->textureCount * 4;
        if (s->useTaggedHeap) {
            h.Size(c);
            int *p = Model_NewTaggedMemoryOrFail(s, c);
            m = ((ModelData *)s->data);
            c = h.size;
            m->textureResources = (void **)(p);
            m = ((ModelData *)s->data);
            q = ((int *)m->textureResources);
        } else {
            h.Size(c);
            int *p = Model_NewMemoryOrFail(s, c);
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
                    int v = TexBank_CreateResource(r);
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
