#include "game/model_data.h"
#include "game/model.h"
#include "game/model_parts.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

void Model_FreeMaterialTweens(Model *s)
{
    if (((ModelMaterialCmds *)s->materials)) {
        if (((ModelData *)s->data)) {
            for (int i = 0; i < ((ModelData *)s->data)->materialCount; i++) {
                if (((ModelMaterialCmds *)s->materials)[i].tween) {
                    Mem_Free(((ModelMaterialCmds *)s->materials)[i].tween);
                    ((ModelMaterialCmds *)s->materials)[i].tween = 0;
                }
            }
        }
        s->flags &= ~0x400;
    }
}
