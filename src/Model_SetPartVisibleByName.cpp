#include "game/model_parts.h"
#include "game/model.h"
#include "game/model_data.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int sceKernelDcacheWritebackRange(const void *, unsigned int);

void Model_SetPartVisibleByName(Model *o, const char *name, unsigned char on)
{
    int i;
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        ModelMesh *e = &((ModelData *)o->data)->meshes[i];
        if (!name || strcmp(e->name, name) == 0) {
            unsigned int *cmd = ((ModelPartCmds *)o->parts)[i].commands;
            unsigned int flags = ((ModelPartCmds *)o->parts)[i].flags;
            if (!on) {
                if (!(flags & 1)) {
                    *cmd++ = 0x10000000 | ((((unsigned int)((ModelPartCmds *)o->parts)[i].end) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)o->parts)[i].end) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)o->parts)[i].commands, 8);
                    ((ModelPartCmds *)o->parts)[i].flags |= 1;
                }
            } else {
                if (flags & 1) {
                    *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)o->parts)[i].commands + 8) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)o->parts)[i].commands, 8);
                    ((ModelPartCmds *)o->parts)[i].flags &= ~1;
                }
            }
        }
    }
}
}
