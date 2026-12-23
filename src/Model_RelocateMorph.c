#include "game/model.h"
#include "game/model_data.h"

#define REL(x) ((x) = (int)((x) ? (int)(x) + (int)&(x) : 0))
typedef struct Src { signed char f0; int f4; unsigned int f8; } Src;
typedef struct Q { int f0, f4, f8, fC; Src *f10; } Q;
typedef struct N { int f0, f4, f8; Q *fC; } N;
typedef struct M { char p0[0x20]; int f20, f24; N *f28; char p2C[0xC]; } M;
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
        M *m = &((ModelData *)c->data)->meshes[i];
        REL(u[i]);
        for (j = 0; (int)j < m->f20; j++) {
            N *node = &m->f28[j];
            REL(u[i][j]);
            for (k = 0; k < node->f8; k++) {
                Src *src;
                Q *item = &node->fC[k];
                unsigned int *cmd;
                REL(u[i][j][k]);
                unsigned int *line = u[i][j][k];
                src = item->f10;
                cmd = (unsigned int *)line;
                int base = Model_GetVertexFormat(c, item->f8, item->f4);
                for (x = 0; item->f0 > x; x++) {
                    if (src->f0) {
                        *cmd++ = (base & (int)&D_FFFFFF) | 0x12000000;
                        *cmd++ = (0xF & (src->f8 >> 24)) << 16 | 0x10000000;
                        *cmd++ = (src->f8 & (int)&D_FFFFFF) | 0x1000000;
                        *cmd++ = src->f4 | 0x4040000;
                    }
                    else {
                        *cmd++ = 0x12000000 | (base & (int)&D_FFFFFF);
                        *cmd++ = (int)((src->f8 >> 24) & 0xF) << (unsigned)16 | 0x10000000;
                        *cmd++ = (src->f8 & (int)&D_FFFFFF) | 0x1000000;
                        *cmd++ = src->f4 | 0x4030000;
                    }
                    src++;
                }
            }
        }
    }
    for (i = 0; i < ((ModelData *)c->data)->materialCount; i++) REL(d->f10[i].f0);
}
