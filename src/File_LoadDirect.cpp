typedef long long s64;
extern "C" {
int sprintf(char *, const char *, ...);
int Binder_GetFileSize(char *, s64 *);
void *Heap_Get(int);
void *Heap_NewTaggedOrFail(void *, unsigned int, int, int, const char *, int);
void *Heap_NewOrFail(void *, unsigned int, int, int, const char *, int);
void Binder_LoadFile(void *, char *, s64, s64, void *, s64);
void func_0897C300(void *, int *);
void func_0896E640(void);
void sceKernelDelayThread(int);
void sceKernelCheckCallback(void);
extern void *g_FileLoader;
extern const char D_089BE6EC[1], D_089BE6B8[1];
extern s64 D_089BE6F8[1];

void *File_LoadDirect(const char *path, int flags, int *out, int heap, void *(*get)(unsigned int, int), void *put)
{
    s64 size;
    int state;
    char buf[256];
    void *p;
    sprintf(buf, D_089BE6EC, path);
    if (Binder_GetFileSize(buf, &size)) {
        return 0;
    }
    if ((flags & 0x20000) && get && put)
        p = get((unsigned int)size, 0x10);
    else if (flags & 4)
        p = Heap_NewTaggedOrFail(Heap_Get(heap), (unsigned int)size, 3, 0x10, D_089BE6B8, 0xFF);
    else
        p = Heap_NewOrFail(Heap_Get(heap), (unsigned int)size, 3, 0x10, D_089BE6B8, 0x107);
    Binder_LoadFile(g_FileLoader, buf, 0, size, p, size);
    for (;;) {
        func_0897C300(g_FileLoader, &state);
        if (state == 2)
            break;
        if (state == 3) {
            return 0;
        }
        func_0896E640();
        sceKernelDelayThread(10000);
        sceKernelCheckCallback();
    }
    if (out)
        *out = (int)size;
    return p;
}
}
