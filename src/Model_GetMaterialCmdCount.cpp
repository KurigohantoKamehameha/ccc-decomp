#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"

extern "C" {
int TexRef_GetClutCmdCount(struct TexRef *);

int Model_GetMaterialCmdCount(struct Model *o, int i)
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
