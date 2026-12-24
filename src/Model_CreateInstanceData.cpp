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

extern "C" void Model_CreateInstanceData(Model *model, unsigned char tagged)
{
    model->tagged = tagged;
    if (model->local) {
        Model_FreeMemory(model, model->local);
        model->local = 0;
    }
    if (model->world) {
        Model_FreeMemory(model, model->world);
        model->world = 0;
    }
    int size = model->data->bones * sizeof(struct Mat44);
    if (tagged) {
        model->local = (struct Mat44 *)Model_NewTaggedMemoryOrFail(model, size);
        model->world = (struct Mat44 *)Model_NewTaggedMemoryOrFail(model, size);
    } else {
        model->local = (struct Mat44 *)Model_NewMemoryOrFail(model, size);
        model->world = (struct Mat44 *)Model_NewMemoryOrFail(model, size);
    }
    for (int i = 0; i < model->data->bones; i++) {
        Vfpu_Mat4Identity(&model->local[i]);
        Vfpu_Mat4Identity(&model->world[i]);
    }
    if (tagged)
        model->track = NewPool(model->data->nodes);
    else
        model->track = (struct TexRef *)__vec_new(0, model->data->nodes, sizeof(struct TexRef), TexRef_Ctor);
    if (!(model->data->flags & 4)) {
        for (int i = 0; i < model->data->nodes; i++) {
            void *t = model->data->node[i].track;
            if (t)
                TexRef_SetTexture(&model->track[i], t);
        }
    } else {
        for (int i = 0; i < model->data->nodes; i++) {
            void *t = model->data->node[i].track;
            if (t) {
                if (model->data->names[i])
                    TexRef_SetTexture(&model->track[i], model->data->names[i]);
                else
                    TexRef_SetTexture(&model->track[i], t);
            }
        }
    }
    Model_BuildBindPose(model);
    if (model->data->flags & 1)
        Model_BuildDrawLists(model);
}
