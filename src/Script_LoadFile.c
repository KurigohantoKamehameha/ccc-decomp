struct Script {
    char pad0[0x8];
    char *f08;
    char *f0C;
    int f10;
    int f14;
    int f18;
    char pad1C[0x44 - 0x1C];
    char *volatile f44;
    char pad48[0x50 - 0x48];
    char f50[0x28];
    char pad78[0x80 - 0x78];
    void *f80;
    char pad84[0xD4 - 0x84];
    struct Script *fD4;
};
void *File_Load(const char *, int, int, int, int, int);
void *memset(void *, int, int);
int Script_LoadFile(struct Script *s, const char *path) {
    int *hdr;
    s->f80 = File_Load(path, 0, 0, -1, 0, 0);
    hdr = (int *)s->f80;
    if (!hdr) return 0;
    s->fD4 = s;
    s->f44 = (char *)hdr;
    {
        int o0 = hdr[0];
        char *b0 = s->f44;
        char *b1 = s->f44;
        int o1;
        s->f08 = b0 + o0;
        o1 = hdr[1];
        s->f14 = 0;
        s->f0C = b1 + o1;
    }
    s->f10 = 0;
    memset(s->f50, 0, 0x28);
    s->f18 = 0;
    return 1;
}
