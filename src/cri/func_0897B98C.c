#include "game/ref.h"
#include "game/addr.h"

struct Loader { int f00; int f04; int f08; int sync[39]; int stream; int fAC; int fB0; int state; int device; int fBC; int task; int padC4[2]; signed char hasHandle; signed char skipClamp; signed char fCE; signed char fCF; signed char fD0; signed char fD1; int padD4[4]; REF(void) binder; int crc; REF(char) path; int id; int padF4; long long extractSize; REF(char) openPath; int pad104; long long offset; long long size; int handle; int pad11C; long long position; int user; int f12C; };
typedef void (*Trace)(void *, Addr, Addr, Addr, const char *, long long, long long, const char *, long long, void *, Addr);
extern REF_OF(Trace) D_08AF14F0;
extern REF(void) D_08AF14F4;
extern void func_089848EC(int, const char *);
extern void func_08984A78(int, const char *, int);
extern int func_089769D0(int, int);
extern void func_0897BFD8(struct Loader *, int);
extern int func_0897C71C(Addr, int, int, int, int, int, int, int, int, int, long long, int, int, int, long long);
extern int func_0897C6C4(Addr);
extern int func_0897C704(Addr);
extern void func_0897F2D0(void *, int, void (*)(struct Loader *), struct Loader *);
extern void func_0897BDD8(struct Loader *);
extern const char D_08A23D74[], D_08A23D68[], D_08A23C74[], D_08A23CB4[], D_08A23D08[], D_08A23D44[];

int func_0897B98C(struct Loader *loader, long long offset, int size, void *buffer, int bufferSize)
{
    int needsExtract, work, canStream, isHint, result;
    if (loader->state == 1) {
        func_089848EC(0, D_08A23D74);
        return -1;
    }
    if (size < 0 || bufferSize < 0) {
        func_08984A78(0, D_08A23D68, -2);
        return -2;
    }
    needsExtract = 0;
    work = 0;
    if (loader->user == 0 || offset != 0 || size == 0 || size < loader->extractSize || bufferSize < loader->extractSize)
        canStream = 0;
    else
        canStream = loader->fD0;
    if (loader->extractSize != loader->size) {
        if (offset != 0) {
            func_089848EC(0, D_08A23C74);
            goto fail;
        }
        if (size > 0 && size < loader->extractSize) {
            func_089848EC(0, D_08A23CB4);
            goto fail;
        }
        if (bufferSize > 0 && bufferSize < loader->extractSize) {
            func_089848EC(0, D_08A23D08);
            goto fail;
        }
        if (size != 0 && bufferSize != 0) {
            needsExtract = 1;
            work = func_089769D0(0, loader->f12C);
        }
    }
    if (loader->fAC == 0 || (needsExtract != 0 && loader->fB0 == 0)) {
        func_089848EC(0, D_08A23D44);
        goto fail;
    }
    if (loader->skipClamp == 0 && loader->size >= 0 && offset + size > loader->size)
        size = loader->size - offset;
    func_0897BFD8(loader, 0);
    loader->fD1 = 0;
    isHint = 0;
    result = loader->hasHandle == 0;
    if (result)
        isHint = loader->fCF;
    loader->position = offset;
    if (D_08AF14F0 != 0) {
        int kind;
        if (size > 0)
            kind = 2;
        else
            {
                kind = 1;
                if (loader->fCF != 0)
                    kind = 3;
            }
        D_08AF14F0(D_08AF14F4, loader->task, kind, loader->id, loader->path, offset, size, loader->openPath, loader->offset + loader->position, loader->binder, loader->device);
    }
    result = func_0897C71C(loader->stream, loader->fBC, loader->handle, isHint, canStream, loader->user, needsExtract, work, (int)(Addr)loader->openPath, loader->fCE, loader->offset + loader->position, size, (int)(Addr)buffer, bufferSize, loader->extractSize);
    if (result != 0) {
        func_0897BFD8(loader, 3);
        return result;
    }
    if (func_0897C6C4(loader->stream) == 6) {
        loader->handle = func_0897C704(loader->stream);
        func_0897BFD8(loader, 2);
    } else {
        func_0897F2D0(loader->sync, loader->task, func_0897BDD8, loader);
        func_0897BFD8(loader, 1);
    }
    return 0;
fail:
    func_0897BFD8(loader, 3);
    return -1;
}
