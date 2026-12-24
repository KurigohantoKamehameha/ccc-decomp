#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
void Model_SetMeshVisible(Model *o, int i, unsigned char on)
{
    struct ModelData *t = (ModelData *)o->data;
    if (!t || i >= t->meshCount || i < 0)
        return;
    if (o->flags & 0x20) {
        Model_SetPartVisible(o, i, on);
        return;
    }
    if (!on)
        ((struct ModelMesh *)t->meshes)[i].flags |= 1;
    else
        ((struct ModelMesh *)t->meshes)[i].flags &= ~1;
}
}
