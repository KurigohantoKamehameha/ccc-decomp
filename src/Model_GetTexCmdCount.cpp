#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"

extern "C" int TexRef_GetClutCmdCount(TexRef *);

extern "C" int Model_GetTexCmdCount(Model *o, int i)
{
    int n = 0;
    int j = ((ModelData *)o->data)->materials[i].texture;
    if (j != -1)
        n = TexRef_GetClutCmdCount(&((TexRef *)o->textures)[j]) + 7;
    return n + 1;
}
