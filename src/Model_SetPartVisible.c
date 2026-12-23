typedef struct Patch { unsigned int *cmd; unsigned int addr; unsigned int flags; int pad; } Patch;
typedef struct Obj { char pad[0x204]; Patch *patch; } Obj;
int sceKernelDcacheWritebackRange(const void *, unsigned int);
void Model_SetPartVisible(Obj *o, int i, unsigned char on)
{
    unsigned int *cmd = o->patch[i].cmd;
    unsigned int flags = o->patch[i].flags;
    if (!on) {
        if (!(flags & 1)) {
            *cmd++ = 0x10000000 | ((o->patch[i].addr >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (o->patch[i].addr & 0xFFFFFF);
            sceKernelDcacheWritebackRange(o->patch[i].cmd, 8);
            o->patch[i].flags |= 1;
        }
    } else {
        if (flags & 1) {
            *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (((unsigned int)o->patch[i].cmd + 8) & 0xFFFFFF);
            sceKernelDcacheWritebackRange(o->patch[i].cmd, 8);
            o->patch[i].flags &= ~1;
        }
    }
}
