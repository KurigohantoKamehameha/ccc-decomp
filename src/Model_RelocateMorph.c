#include "game/model.h"
#include "game/model_data.h"

#define REL(x) ((x) = (int)((x) ? (int)(x) + (int)&(x) : 0))

typedef struct BoneSet { int num, bones; } BoneSet;
typedef struct MatList { int cmds, f4; } MatList;
typedef struct D { BoneSet *sets; int numSets, size; unsigned int ***prims; MatList *mats; } D;

extern int D_FFFFFF;
int Model_GetVertexFormat(Model *, int, int);
void Model_RelocateMorph(Model *c)
{
    D *d = ((ModelData *)c->data)->drawPack;
    unsigned int ***u;
    int i, j, k, x;
    REL(d->sets);
    REL(d->mats);
    REL(d->prims);
    for (i = 0; (int)d->numSets > i; i++) REL(d->sets[i].bones);
    u = d->prims;
    for (i = 0; i < ((ModelData *)c->data)->meshCount; i++) {
        ModelMesh *m = &((ModelData *)c->data)->meshes[i];
        REL(u[i]);
        for (j = 0; (int)j < m->count; j++) {
            MeshGroup *node = &m->groups[j];
            REL(u[i][j]);
            for (k = 0; k < node->count; k++) {
                DrawRange *src;
                MeshBatch *item = &node->batches[k];
                unsigned int *cmd;
                REL(u[i][j][k]);
                unsigned int *line = u[i][j][k];
                src = item->ranges;
                cmd = (unsigned int *)line;
                int base = Model_GetVertexFormat(c, item->format, item->type);
                for (x = 0; item->count > x; x++) {
                    if (src->strip) {
                        *cmd++ = (base & (int)&D_FFFFFF) | 0x12000000;
                        *cmd++ = (0xF & (((unsigned int)src->vertices) >> 24)) << 16 | 0x10000000;
                        *cmd++ = (((unsigned int)src->vertices) & (int)&D_FFFFFF) | 0x1000000;
                        *cmd++ = src->count | 0x4040000;
                    }
                    else {
                        *cmd++ = 0x12000000 | (base & (int)&D_FFFFFF);
                        *cmd++ = (int)((((unsigned int)src->vertices) >> 24) & 0xF) << (unsigned)16 | 0x10000000;
                        *cmd++ = (((unsigned int)src->vertices) & (int)&D_FFFFFF) | 0x1000000;
                        *cmd++ = src->count | 0x4030000;
                    }
                    src++;
                }
            }
        }
    }
    for (i = 0; i < ((ModelData *)c->data)->materialCount; i++) REL(d->mats[i].cmds);
}
