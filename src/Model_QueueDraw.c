#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
struct CmdBuf {
    unsigned int *cur;
};
struct Entry28 {
    int f00;
    int idx;
    int f08;
    int f0C;
};
struct Entry1C {
    char pad0[0x20];
    int count;
    int f24;
    struct Entry28 *f28;
    char pad2C[0xC];
};

extern struct CmdBuf *g_RenderQueue;
void RenderQueue_Select(int);
void sceVfpuMemcpy(void *, void *, int);
void sceGuSetMatrix(int, void *);
void func_08996744(int);
void sceGuCallList(void *);
void Model_QueueDraw(struct Model *a0) {
    int i;
    unsigned int *p;
    RenderQueue_Select(1);
    p = g_RenderQueue->cur;
    *p = 0x12;
    sceVfpuMemcpy(p + 4, a0->matrix.m, 0x40);
    g_RenderQueue->cur += 0x14;
    *g_RenderQueue->cur = 0;
    sceGuSetMatrix(2, a0->matrix.m);
    func_08996744(0);
    for (i = 0; i < ((ModelData *)a0->data)->meshCount; i++) {
        struct Entry1C *sub = &((ModelData *)a0->data)->meshes[i];
        int j;
        int flag = 0;
        void *dl;
        for (j = 0; j < sub->count; j++) { struct Entry28 *e = &sub->f28[j]; if (e->idx != -1 && (((ModelMaterialCmds *)a0->materials)[e->idx].flags & 3)) { flag = 1; break; } }
        dl = ((void *)((ModelPartCmds *)a0->parts)[i].commands);
        if (flag) {
            unsigned int *q = g_RenderQueue->cur;
            q[0] = 0x1E;
            q[1] = (unsigned int)dl;
            g_RenderQueue->cur += 2;
            *g_RenderQueue->cur = 0;
        } else {
            sceGuCallList(dl);
        }
    }
    *g_RenderQueue->cur = 0x13;
    g_RenderQueue->cur += 1;
    *g_RenderQueue->cur = 0;
}
