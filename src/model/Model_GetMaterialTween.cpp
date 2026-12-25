#include "game/model.h"
#include "game/model_parts.h"
#include "game/model_data.h"
#include "game/vec_copy.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

struct Node {
    int f0;
    char pad0[0xC];
    int uvMode;
    char pad1[0xC];
    Pos2W uv;
    char pad2[0x3C];
    float angle;
    Pos2W offset;
    int colorMode;
    char pad3[0x8];
    unsigned int color;
    char pad4[0x10];

    Node() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

Node *Model_GetMaterialTween(Model *model, const char *name)
{
    Node *res = 0;
    int i;
    if (!((ModelMaterialCmds *)model->materials))
        return 0;
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        char buf[0x21];
        ModelMaterial *material = &((ModelData *)model->data)->materials[i];
        memset(buf, 0, 0x21);
        memcpy(buf, material->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((Node *)((ModelMaterialCmds *)model->materials)[i].tween);
            break;
        }
    }
    if (i == ((ModelData *)model->data)->materialCount)
        return 0;
    if (!res) {
        if (model->useTaggedHeap) {
            ((ModelMaterialCmds *)model->materials)[i].tween = (MaterialTween *)(new (1) Node);
        } else {
            ((ModelMaterialCmds *)model->materials)[i].tween = (MaterialTween *)(new Node);
        }
        res = ((Node *)((ModelMaterialCmds *)model->materials)[i].tween);
        res->f0 = 0;
        res->uvMode = 0;
        res->uv = Pos2W(0.0f, 0.0f);
        res->offset = Pos2W(0.0f, 0.0f);
        res->angle = 0.0f;
        res->colorMode = 0;
        res->color = 0xFF9B9B9B;
    }
    return res;
}
