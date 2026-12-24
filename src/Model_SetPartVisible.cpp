#include "game/model_parts.h"
#include "game/model.h"
#include "game/model_funcs.h"

extern "C" {
int sceKernelDcacheWritebackRange(const void *, unsigned int);

void Model_SetPartVisible(Model *o, int i, unsigned char on)
{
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
