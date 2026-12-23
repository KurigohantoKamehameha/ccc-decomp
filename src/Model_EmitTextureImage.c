#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
typedef struct E { char p[0x2C]; int id; char q[0x3C - 0x30]; } E;



int TexRef_WriteImageCmds(TexRef *, int, int);
int TexRef_WriteClutCmds(TexRef *, int);
int Model_EmitTextureImage(Model *o, int v, int idx)
{
    E *e = &((ModelData *)o->data)->shapes[idx];
    if (e->id != -1) {
        v = TexRef_WriteImageCmds(&((TexRef *)o->textures)[e->id], v, 0);
        v = TexRef_WriteClutCmds(&((TexRef *)o->textures)[e->id], v);
    }
    return v;
}
