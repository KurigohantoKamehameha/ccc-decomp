typedef struct Ent { char pad[0x10]; int f10; int f14; } Ent;
extern char D_089BE718[];
extern char D_089BE710[];
extern int sprintf(char *, const char *, ...);
extern Ent *func_0890D3C4(const char *);
extern int func_0890BB48(int, int, int *, int, int);
extern int func_0890D900(int, const char *);
extern void ObjFile_ResetPackRefs(Ent *, const char *, int, unsigned int, int, int, int, int);
extern void ObjFile_CreatePackEntry(const char *, int, unsigned int, int, int, int, int);
int Pak_Open(const char *name, unsigned int flags, int mode, int a, int b)
{
    char path[0x100];
    int size;
    Ent *e;
    int r;
    int m;
    sprintf(path, D_089BE718, name);
    e = func_0890D3C4(path);
    if (e) {
        size = 0;
        r = func_0890BB48(e->f10, e->f14, &size, a, b);
        sprintf(path, D_089BE710, name);
        if (a && b)
            flags |= 0x20000;
        e = func_0890D3C4(path);
        m = func_0890D900(mode, path);
        if (e)
            ObjFile_ResetPackRefs(e, path, r, flags, size, m, a, b);
        else
            ObjFile_CreatePackEntry(path, r, flags, size, m, a, b);
        return r;
    }
    return 0;
}
