#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/tex_ref_funcs.h"

extern "C" {
int Model_GetMaterialCmdCount(Model *o, int i)
{
    int j = ((struct ModelData *)o->data)->materials[i].texture;
    int n = 9;
    if (j != -1) {
        n = TexRef_GetClutCmdCount(&((struct TexRef *)o->textures)[j]) + 14;
        n += 2;
        return n + 1;
    }
    return n;
}
}
