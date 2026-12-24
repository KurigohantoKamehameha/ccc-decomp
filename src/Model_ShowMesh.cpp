#include "game/model.h"
#include "game/model_data.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void Model_ShowMesh(Model *m, const char *name, unsigned char show)
{
    struct ModelMesh *s = 0;
    int i;
    if (((struct ModelData *)m->data) == 0)
        return;
    if (m->flags & 0x20) {
        Model_SetPartVisibleByName(m, name, show);
        return;
    }
    for (i = 0; i < ((struct ModelData *)m->data)->meshCount; i++) {
        s = &((struct ModelData *)m->data)->meshes[i];
        if (!name || strcmp(s->name, name) == 0) {
            if (!show)
                s->flags |= 1;
            else
                s->flags &= ~1;
        }
    }
}
}
