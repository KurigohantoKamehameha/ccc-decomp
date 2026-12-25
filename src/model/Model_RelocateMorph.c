#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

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

void Model_RelocateMorph(Model *model)
{
    D *pack = ((ModelData *)model->data)->drawPack;
    unsigned int ***prims;
    int i, j, k, x;
    REL(pack->sets);
    REL(pack->mats);
    REL(pack->prims);
    for (i = 0; (int)pack->numSets > i; i++)
        REL(pack->sets[i].bones);
    prims = pack->prims;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        REL(prims[i]);
        for (j = 0; (int)j < mesh->count; j++) {
            MeshGroup *group = &mesh->groups[j];
            REL(prims[i][j]);
            for (k = 0; k < group->count; k++) {
                DrawRange *range;
                MeshBatch *batch = &group->batches[k];
                unsigned int *cmd;
                REL(prims[i][j][k]);
                unsigned int *primCmds = prims[i][j][k];
                range = batch->ranges;
                cmd = (unsigned int *)primCmds;
                int vfmt = Model_GetVertexFormat(model, batch->format, batch->type);
                for (x = 0; batch->count > x; x++) {
                    if (range->strip) {
                        *cmd++ = (vfmt & 0xFFFFFF) | 0x12000000;
                        *cmd++ = (0xF & (((unsigned int)range->vertices) >> 24)) << 16 | 0x10000000;
                        *cmd++ = (((unsigned int)range->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = range->count | 0x4040000;
                    } else {
                        *cmd++ = 0x12000000 | (vfmt & 0xFFFFFF);
                        *cmd++ = (int)((((unsigned int)range->vertices) >> 24) & 0xF) << (unsigned)16 | 0x10000000;
                        *cmd++ = (((unsigned int)range->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = range->count | 0x4030000;
                    }
                    range++;
                }
            }
        }
    }
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++)
        REL(pack->mats[i].cmds);
}
