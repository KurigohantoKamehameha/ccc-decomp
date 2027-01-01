#include "game/ref.h"
#include "game/addr.h"

struct Info { int handle; int pad4; long long offset; long long size; long long extractSize; REF(char) path; int crc; int user; int subHandle; REF(char) subPath; int pad34; long long subOffset; };
struct Status { int state; int count; int pad[2]; };
struct Loader { int f00; int f04; int f08; int pad0C[40]; int fAC; int fB0; int state; unsigned device; int fBC; int padC0[3]; unsigned char fCC; unsigned char padCD[4]; unsigned char fD1; int padD4[4]; REF(void) binder; int crc; REF(char) path; int id; int padF4; long long extractSize; REF(char) openPath; int pad104; long long offset; long long size; int handle; int pad11C; long long f120; int user; int f12C; REF(char) rootPath; int rootHandle; long long rootOffset; };
extern char *func_0897D498(int, int, const char *);
extern void func_0897BFD8(struct Loader *, int);
extern void func_089733A8(void *, const char *, struct Info *, int, int, int *);
extern int func_08973674(void *, int, struct Info *, int *);
extern void func_089730A8(void *, struct Status *);
extern void func_08984910(int, const char *, Addr);
extern void func_089848EC(int, const char *);
extern int func_08973E54(int);
extern int strncmp(const char *, const char *, unsigned);
extern void *func_0898432C(void);
extern int func_08978984(void *, const char *, int, int, int *);
extern int func_08978794(const char *, unsigned *, int *);
extern int func_0897DE38(unsigned);
extern int func_089769B8(int);
extern const char D_08A23C38[], D_08A23B10[], D_08A23B5C[], D_08A23B90[], D_08A23B68[], D_08A23BF4[], D_08A23AC8[], D_08A23BC4[];

int func_0897B5BC(struct Loader *loader, void *binder, const char *path, int id, int handle)
{
    struct Status status;
    struct Info info;
    int found;
    int *handlePointer;
    if (loader->state == 1) {
        func_089848EC(0, D_08A23C38);
        return -1;
    }
    loader->device = -1;
    loader->fAC = 0;
    loader->fB0 = 0;
    loader->fBC = 0;
    loader->binder = binder;
    loader->crc = 0;
    loader->path = func_0897D498(loader->f04, loader->f08, path);
    loader->offset = 0;
    loader->f120 = 0;
    loader->handle = handle;
    loader->id = id;
    loader->extractSize = -1;
    loader->openPath = 0;
    loader->size = -1;
    loader->rootPath = 0;
    loader->rootOffset = -1;
    loader->rootHandle = 0;
    loader->user = 0;
    loader->f12C = 0;
    func_0897BFD8(loader, 0);
    loader->fD1 = 0;
    loader->fCC = 0;
    found = 0;
    if (binder != 0) {
        if (path != 0 && id < 0) {
            func_089733A8(binder, path, &info, loader->f04, loader->f08, &found);
            func_089730A8(binder, &status);
            if ((status.state != 2 || status.count != 0) && found == 0)
                func_08984910(1, D_08A23BF4, path);
        } else if (path == 0 && id >= 0) {
            {
                int *flag = &found;
                func_08973674(binder, id, &info, flag);
            }
            if (found == 0) {
                func_08984910(0, D_08A23AC8, id);
                {
        func_0897BFD8(loader, 3);
        return -1;
    }
            }
        } else {
            func_089848EC(0, D_08A23BC4);
            {
        func_0897BFD8(loader, 3);
        return -1;
    }
        }
        if (found != 0) {
            if (info.subPath == 0) {
                loader->openPath = info.path;
                loader->handle = info.handle;
                loader->offset = info.offset;
                loader->rootOffset = -1;
                loader->rootPath = 0;
                loader->rootHandle = 0;
            } else {
                loader->openPath = info.subPath;
                loader->handle = info.subHandle;
                loader->offset = info.subOffset;
                loader->rootPath = info.path;
                loader->rootHandle = info.handle;
                loader->rootOffset = info.offset;
            }
            loader->crc = info.crc;
            loader->user = info.user;
            loader->size = info.size;
            loader->extractSize = info.extractSize;
            if (loader->handle != 0)
                loader->fCC = 1;
            if (loader->crc != 0)
                loader->f12C = func_08973E54(loader->crc);
        }
    }
    if (found == 0)
        loader->openPath = loader->path;
    if (loader->openPath == 0) {
        func_089848EC(0, D_08A23B10);
        {
        func_0897BFD8(loader, 3);
        return -1;
    }
    }
    handlePointer = &loader->handle;
    if (loader->handle == 0 && strncmp(loader->openPath, D_08A23B5C, 9) == 0) {
        if (func_08978984(func_0898432C(), loader->openPath, 3, 0, handlePointer) != 0) {
            func_089848EC(0, D_08A23B90);
            return -3;
        }
    }
    if (func_08978794(loader->openPath, &loader->device, &loader->fBC) != 0) {
        func_089848EC(0, D_08A23B68);
        {
        func_0897BFD8(loader, 3);
        return -1;
    }
    }
    if (loader->device >= 8) {
        func_0897BFD8(loader, 3);
        return -1;
    }
    loader->fAC = func_0897DE38(loader->device);
    loader->fB0 = func_089769B8(0);
    return 0;
}
