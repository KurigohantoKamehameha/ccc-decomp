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
    float x, y;
    int z, w;
    LocalVec4() {}
    LocalVec4(float a, float b) { x = a; y = b; }
};
struct Node {
    int f0;
    char pad0[0xC];
    int uvMode;
    char pad1[0xC];
    LocalVec4 uv;
    char pad2[0x3C];
    float angle;
    LocalVec4 offset;
    int colorMode;
    char pad3[0x8];
    unsigned int color;
    char pad4[0x10];
    Node() {}
    static void *operator new(unsigned int n) { return Mem_New(n); }
    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

extern "C" Node *Model_GetMaterialTween(Model *s, const char *name) {
    Node *res = 0;
    int i;
    if (!((ModelMaterialCmds *)s->materials)) return 0;
    for (i = 0; i < ((ModelData *)s->data)->materialCount; i++) {
        char buf[0x21];
        ModelMaterial *e = &((ModelData *)s->data)->materials[i];
        memset(buf, 0, 0x21);
        memcpy(buf, e->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((Node *)((ModelMaterialCmds *)s->materials)[i].tween);
            break;
        }
    }
    if (i == ((ModelData *)s->data)->materialCount) return 0;
    if (!res) {
        if (s->useTaggedHeap) {
            ((ModelMaterialCmds *)s->materials)[i].tween = (MaterialTween *)(new (1) Node);
        } else {
            ((ModelMaterialCmds *)s->materials)[i].tween = (MaterialTween *)(new Node);
        }
        res = ((Node *)((ModelMaterialCmds *)s->materials)[i].tween);
        res->f0 = 0;
        res->uvMode = 0;
        res->uv = LocalVec4(0.0f, 0.0f);
        res->offset = LocalVec4(0.0f, 0.0f);
        res->angle = 0.0f;
        res->colorMode = 0;
        res->color = 0xFF9B9B9B;
    }
    return res;
}
