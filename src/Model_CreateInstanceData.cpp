#include "game/vec.h"
#include "game/tex_ref.h"

struct Node {
    char p0[0x20];
    void *track;
    char p24[0xC];
};

struct Data {
    int bones;
    int f4;
    int nodes;
    struct Node *node;
    char p10[0x38];
    int flags;
    int f4C;
    void **names;
};

struct Model {
    int flags;
    struct Data *data;
    char p8[0x128];
    struct Mat44 *local;
    struct Mat44 *world;
    char p138[8];
    struct TexRef *track;
    char p144[0xE4];
    unsigned char tagged;
};

extern "C" {
extern int g_ArrayHeaderSize;
void Model_FreeMemory(struct Model *, void *);
void *Model_NewTaggedMemoryOrFail(struct Model *, int);
void *Model_NewMemoryOrFail(struct Model *, int);
void *Vfpu_Mat4Identity(void *);
void *Heap3_NewArrayTagged(unsigned, int);
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *__vec_new(void *, int, int, void *(*)(void *));
void *TexRef_Ctor(void *);
void TexRef_SetTexture(struct TexRef *, void *);
void Model_BuildBindPose(struct Model *);
void Model_BuildDrawLists(struct Model *);
}

inline struct TexRef *NewPool(int m)
{
    struct TexRef *r = 0;
    int n;
    int p = (int)Heap3_NewArrayTagged((n = m) * sizeof(struct TexRef) + g_ArrayHeaderSize, 1);
    if (p) {
        int zd = g_ArrayHeaderSize;
        r = (struct TexRef *)func_0898854C((char *)(p + zd), n, sizeof(struct TexRef), TexRef_Ctor, 0);
    }
    return r;
}

extern "C" void Model_CreateInstanceData(struct Model *m, unsigned char tagged)
{
    m->tagged = tagged;
    if (m->local) {
        Model_FreeMemory(m, m->local);
        m->local = 0;
    }
    if (m->world) {
        Model_FreeMemory(m, m->world);
        m->world = 0;
    }
    int size = m->data->bones * sizeof(struct Mat44);
    if (tagged) {
        m->local = (struct Mat44 *)Model_NewTaggedMemoryOrFail(m, size);
        m->world = (struct Mat44 *)Model_NewTaggedMemoryOrFail(m, size);
    } else {
        m->local = (struct Mat44 *)Model_NewMemoryOrFail(m, size);
        m->world = (struct Mat44 *)Model_NewMemoryOrFail(m, size);
    }
    for (int i = 0; i < m->data->bones; i++) {
        Vfpu_Mat4Identity(&m->local[i]);
        Vfpu_Mat4Identity(&m->world[i]);
    }
    if (tagged)
        m->track = NewPool(m->data->nodes);
    else
        m->track = (struct TexRef *)__vec_new(0, m->data->nodes, sizeof(struct TexRef), TexRef_Ctor);
    if (!(m->data->flags & 4)) {
        for (int i = 0; i < m->data->nodes; i++) {
            void *t = m->data->node[i].track;
            if (t)
                TexRef_SetTexture(&m->track[i], t);
        }
    } else {
        for (int i = 0; i < m->data->nodes; i++) {
            void *t = m->data->node[i].track;
            if (t) {
                if (m->data->names[i])
                    TexRef_SetTexture(&m->track[i], m->data->names[i]);
                else
                    TexRef_SetTexture(&m->track[i], t);
            }
        }
    }
    Model_BuildBindPose(m);
    if (m->data->flags & 1)
        Model_BuildDrawLists(m);
}
