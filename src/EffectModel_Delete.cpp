#include "game/model.h"
#include "game/effect_model.h"
#include "game/uv_anim_data.h"
#include "game/motion.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/heap_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/uv_anim_data_funcs.h"
extern "C" char FileBuffer_vtable[1];

extern "C" {
void EffectModel_Delete(EffectModel *effectModel)
{
    if (effectModel) {
        if (((struct UvAnimData *)effectModel->uvAnim)) {
            struct UvAnimData *c = ((struct UvAnimData *)effectModel->uvAnim);
            c->vtable = FileBuffer_vtable;
            if (c->data) {
                c->data = 0;
                c->flags = 0;
            }
            UvAnimData_Dtor(c, 0);
            Heap_FreeOrFail(Heap_Get(3), c);
        }
        if (((struct Motion *)effectModel->motion)) {
            struct Motion *b = ((struct Motion *)effectModel->motion);
            if (b->data)
                b->data = 0;
            Motion_Dtor(b, 0);
            Heap_FreeOrFail(Heap_Get(3), b);
        }
        struct Model *a = ((struct Model *)effectModel->model);
        if (a) {
            a->data = 0;
            Model_Dtor(a, 0);
            Heap_FreeOrFail(Heap_Get(3), a);
        }
        EffectHeap_Free(effectModel);
    }
}
}
