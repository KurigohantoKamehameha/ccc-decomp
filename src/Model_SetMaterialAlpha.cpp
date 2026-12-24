#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"

extern "C" void Model_SetMaterialAlpha(Model *o, int i, unsigned char v)
{
    if (((ModelData *)o->data) && ((ModelMaterialCmds *)o->materials) && i >= 0 &&
        i < ((ModelData *)o->data)->materialCount)
        ((ModelMaterialCmds *)o->materials)[i].alpha = v;
}
