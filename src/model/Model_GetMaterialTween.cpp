#include "game/model.h"
#include "game/model_parts.h"
#include "game/model_data.h"
#include "game/vec_copy.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

struct MaterialTweenNew : MaterialTween {
    MaterialTweenNew() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

MaterialTween *Model_GetMaterialTween(Model *model, const char *name)
{
    MaterialTween *res = 0;
    int i;
    if (!((ModelMaterialCmds *)model->materials))
        return 0;
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        char buf[0x21];
        ModelMaterial *material = &((ModelData *)model->data)->materials[i];
        memset(buf, 0, 0x21);
        memcpy(buf, material->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((ModelMaterialCmds *)model->materials)[i].tween;
            break;
        }
    }
    if (i == ((ModelData *)model->data)->materialCount)
        return 0;
    if (!res) {
        if (model->useTaggedHeap) {
            ((ModelMaterialCmds *)model->materials)[i].tween = new (1) MaterialTweenNew;
        } else {
            ((ModelMaterialCmds *)model->materials)[i].tween = new MaterialTweenNew;
        }
        res = ((ModelMaterialCmds *)model->materials)[i].tween;
        res->f0 = 0;
        res->uv.mode = 0;
        *(Pos2W *)&res->uv.current = Pos2W(0.0f, 0.0f);
        *(Pos2W *)&res->offset = Pos2W(0.0f, 0.0f);
        res->uv.angle = 0.0f;
        res->color.mode = 0;
        res->color.current = 0xFF9B9B9B;
    }
    return res;
}
