#include "game/model.h"

typedef struct Patch { unsigned int *cmd; unsigned int addr; unsigned int flags; int pad; } Patch;

int sceKernelDcacheWritebackRange(const void *, unsigned int);
void Model_SetPartVisible(Model *o, int i, unsigned char on)
{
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
