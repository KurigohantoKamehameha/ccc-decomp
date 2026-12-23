typedef struct Entry { char pad00[0x6C]; void (*freeFn)(void *); } Entry;
extern const char D_089BE700[1];
void *ObjFile_FindDataByName(const char *, int, int *);
int func_0890D900(int, const char *);
void *func_0890C5B0(const char *, int, int *, int, void *(*)(int, int), void (*)(void *));
void sceKernelDcacheWritebackRange(void *, int);
char *strstr(const char *, const char *);
Entry *ObjFile_CreatePackEntry(const char *, void *, int, int, int, void *(*)(int, int), void (*)(void *));
Entry *ObjFile_CreateEntry(const char *, void *, int, int, int);
void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int size;
    void *p = ObjFile_FindDataByName(name, 1, outSize);
    if (!p) {
        int h = func_0890D900(heap, name);
        p = func_0890C5B0(name, flags, &size, h, create, release);
        sceKernelDcacheWritebackRange(p, size);
        if (strstr(name, D_089BE700)) {
            Entry *e = ObjFile_CreatePackEntry(name, p, flags, size, h, create, release);
            if (e) e->freeFn = release;
        } else {
            Entry *e = ObjFile_CreateEntry(name, p, flags, size, h);
            if (e) e->freeFn = release;
        }
        if (outSize) *outSize = size;
    }
    return p;
}
