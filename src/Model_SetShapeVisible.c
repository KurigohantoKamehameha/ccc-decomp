#include "game/model.h"
#include "game/model_data.h"
typedef struct Patch {
    unsigned int *cmd;
    unsigned int addr;
    unsigned int flags;
    int pad;
} Patch;
typedef struct Entry902 {
    char name[0x38];
} Entry902;


int strcmp(const char *, const char *);
int sceKernelDcacheWritebackRange(const void *, unsigned int);
void Model_SetShapeVisible(Model *o, const char *name, unsigned char on) {
    int i;
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        Entry902 *e = &((ModelData *)o->data)->meshes[i];
        if (!name || strcmp(e->name, name) == 0) {
            unsigned int *cmd = ((Patch *)o->parts)[i].cmd;
            unsigned int flags = ((Patch *)o->parts)[i].flags;
            if (!on) {
                if (!(flags & 1)) {
                    *cmd++ = 0x10000000 | ((((Patch *)o->parts)[i].addr >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((Patch *)o->parts)[i].addr & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((Patch *)o->parts)[i].cmd, 8);
                    ((Patch *)o->parts)[i].flags |= 1;
                }
            } else {
                if (flags & 1) {
                    *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((Patch *)o->parts)[i].cmd + 8) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((Patch *)o->parts)[i].cmd, 8);
                    ((Patch *)o->parts)[i].flags &= ~1;
                }
            }
        }
    }
}
