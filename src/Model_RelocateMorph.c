#include "game/model.h"
#include "game/model_data.h"

#define REL(x) ((x) = (int)((x) ? (int)(x) + (int)&(x) : 0))

typedef struct R8 { int f0, f4; } R8;
typedef struct D { R8 *f0; int f4, f8; unsigned int ***fC; R8 *f10; } D;

extern int D_FFFFFF;
int Model_GetVertexFormat(Model *, int, int);
void Model_RelocateMorph(Model *c)
{
    D *d = ((ModelData *)c->data)->f4C;
    unsigned int ***u;
    int i, j, k, x;
    REL(d->f0);
    REL(d->f10);
    REL(d->fC);
    for (i = 0; (int)d->f4 > i; i++) REL(d->f0[i].f4);
    u = d->fC;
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
    for (i = 0; i < ((ModelData *)c->data)->materialCount; i++) REL(d->f10[i].f0);
}
