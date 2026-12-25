#include "game/model.h"
#include "game/model_data.h"

#define REL(x) ((x) = (int)((x) ? (int)(x) + (int)&(x) : 0))

typedef struct MatList {
    int cmds, f4;
} MatList;

typedef struct D {
    ModelBoneSet *sets;
    int numSets, size;
    unsigned int ***prims;
    MatList *mats;
} D;

int Model_GetVertexFormat(Model *, int, int);

void Model_RelocateMorph(Model *model)
{
    D *d = ((ModelData *)model->data)->drawPack;
    unsigned int ***u;
    int i, j, k, x;
    REL(d->sets);
    REL(d->mats);
    REL(d->prims);
    for (i = 0; (int)d->numSets > i; i++)
        REL(d->sets[i].bones);
    u = d->prims;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        REL(u[i]);
        for (j = 0; (int)j < mesh->count; j++) {
            MeshGroup *node = &mesh->groups[j];
            REL(u[i][j]);
            for (k = 0; k < node->count; k++) {
                DrawRange *src;
                MeshBatch *item = &node->batches[k];
                unsigned int *cmd;
                REL(u[i][j][k]);
                unsigned int *line = u[i][j][k];
                src = item->ranges;
                cmd = (unsigned int *)line;
                int base = Model_GetVertexFormat(model, item->format, item->type);
                for (x = 0; item->count > x; x++) {
                    if (src->strip) {
                        *cmd++ = (base & 0xFFFFFF) | 0x12000000;
                        *cmd++ = (0xF & (((unsigned int)src->vertices) >> 24)) << 16 | 0x10000000;
                        *cmd++ = (((unsigned int)src->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = src->count | 0x4040000;
                    } else {
                        *cmd++ = 0x12000000 | (base & 0xFFFFFF);
                        *cmd++ = (int)((((unsigned int)src->vertices) >> 24) & 0xF) << (unsigned)16 | 0x10000000;
                        *cmd++ = (((unsigned int)src->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = src->count | 0x4030000;
                    }
                    src++;
                }
            }
        }
    }
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++)
        REL(d->mats[i].cmds);
}
