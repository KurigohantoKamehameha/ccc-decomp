typedef struct Patch {
    unsigned int *cmd;
    unsigned int addr;
    unsigned int flags;
    int pad;
} Patch;
typedef struct Entry902 {
    char name[0x38];
} Entry902;
typedef struct Data902 {
    int pad0[6];
    int count;
    Entry902 *entries;
} Data902;
typedef struct Obj902 {
    int pad0;
    Data902 *data;
    int pad8[0x7F];
    Patch *patch;
} Obj902;
int strcmp(const char *, const char *);
int sceKernelDcacheWritebackRange(const void *, unsigned int);
void Model_SetShapeVisible(Obj902 *o, const char *name, unsigned char on) {
    int i;
    for (i = 0; i < o->data->count; i++) {
        Entry902 *e = &o->data->entries[i];
        if (!name || strcmp(e->name, name) == 0) {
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
    }
}
