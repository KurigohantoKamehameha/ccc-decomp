extern "C" {
typedef struct Ent {
    char pad[0x10];
    int data;
    int length;
} Ent;

extern char D_089BE718[];
extern char D_089BE710[];
extern int sprintf(char *, const char *, ...);
extern Ent *ObjFile_FindEntry(const char *);
extern int Lz_Decode(int, int, int *, int, int);
extern int File_PickHeap(int, const char *);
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
    e = ObjFile_FindEntry(path);
    if (e) {
        size = 0;
        r = Lz_Decode(e->data, e->length, &size, a, b);
        sprintf(path, D_089BE710, name);
        if (a && b)
            flags |= 0x20000;
        e = ObjFile_FindEntry(path);
        m = File_PickHeap(mode, path);
        if (e)
            ObjFile_ResetPackRefs(e, path, r, flags, size, m, a, b);
        else
            ObjFile_CreatePackEntry(path, r, flags, size, m, a, b);
        return r;
    }
    return 0;
}
}
