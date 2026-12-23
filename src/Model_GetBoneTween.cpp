#include "game/model.h"
#include "game/model_parts.h"
#include "game/model_data.h"
#include "game/funcs.h"
extern "C" {
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void *Heap3_NewTagged(unsigned int, int);
}
struct __attribute__((aligned(16))) LocalVec4 {
    float x, y, z;
    int w;
    LocalVec4() {}
    LocalVec4(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Node {
    int f0;
    char pad0[0xC];
    int f10;
    char pad1[0x3C];
    LocalVec4 v50;
    int f60;
    char pad2[0x3C];
    LocalVec4 vA0;
    int fB0;
    char pad3[0x3C];
    LocalVec4 vF0;
    Node() {}
    static void *operator new(unsigned int n) { return Mem_New(n); }
    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

extern "C" Node *Model_GetBoneTween(Model *s, const char *name) {
    Node *res = 0;
    int i;
    if (!((ModelPartCmds *)s->parts)) return 0;
    for (i = 0; i < ((ModelData *)s->data)->meshCount; i++) {
        char buf[0x21];
        ModelMesh *e = &((ModelData *)s->data)->meshes[i];
        memset(buf, 0, 0x21);
        memcpy(buf, e->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((Node *)((ModelPartCmds *)s->parts)[i].tweens);
            break;
        }
    }
    if (i == ((ModelData *)s->data)->meshCount) return 0;
    if (!res) {
        if (s->useTaggedHeap) {
            ((ModelPartCmds *)s->parts)[i].tweens = (BoneTweens *)(new (1) Node);
        } else {
            ((ModelPartCmds *)s->parts)[i].tweens = (BoneTweens *)(new Node);
        }
        res = ((Node *)((ModelPartCmds *)s->parts)[i].tweens);
        res->f0 = 0;
        res->v50 = LocalVec4(0.0f, 0.0f, 0.0f);
        res->f10 = 0;
        res->vF0 = LocalVec4(0.0f, 0.0f, 0.0f);
        res->fB0 = 0;
        res->vA0 = LocalVec4(1.0f, 1.0f, 1.0f);
        res->f60 = 0;
    }
    return res;
}
