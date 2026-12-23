#include "game/model.h"
#include "game/model_data.h"
struct Shape { char name[0x2C]; int flags; char pad[0x38 - 0x30]; };


int Model_SetPartVisibleByName(struct Model *, const char *, int);
int strcmp(const char *, const char *);
void Model_ShowMesh(struct Model *m, const char *name, unsigned char show) {
    struct Shape *s = 0;
    int i;
    if (((struct ModelData *)m->data) == 0) return;
    if (m->flags & 0x20) {
        Model_SetPartVisibleByName(m, name, show);
        return;
    }
    for (i = 0; i < ((struct ModelData *)m->data)->meshCount; i++) {
        s = &((struct ModelData *)m->data)->meshes[i];
        if (!name || strcmp(s->name, name) == 0) {
            if (!show) s->flags |= 1;
            else s->flags &= ~1;
        }
    }
}
