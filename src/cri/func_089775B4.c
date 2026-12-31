#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Loader { char pad00[8]; int binder; char pad0C[0x200]; int f20C, f210, f214; long long needed; int status, f224, f228; REF(void) buffer; int size, count, capacity, infos, f240, f244; char pad248[0xC]; int state; int fixedBuffer; int f25C; int f260; };
extern const char D_08A22E28[UNSIZED], D_08A22E0C[UNSIZED], D_08A22D24[UNSIZED], D_08A22DBC[UNSIZED], D_08A22D8C[UNSIZED], D_08A22D60[UNSIZED];
extern struct Loader *func_089774F0(Addr);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern int func_08975FA0(Addr, int, int, void *, int, int, int);

int func_089775B4(int handle, void *buffer, long long size, int infos, int capacity)
{
    struct Loader *loader = func_089774F0(handle);
    if (loader == 0) {
        func_08984A78(0, D_08A22E28, -2);
        return -2;
    }
    if (buffer == 0) {
        if (loader->fixedBuffer == 0) {
            loader->status = 3;
            func_089848EC(0, D_08A22E0C);
            return -1;
        }
    } else if (loader->fixedBuffer == 0 && size < loader->needed) {
        func_089848EC(0, D_08A22D24);
        return -1;
    }
    if (loader->f260 != 0 || loader->status == 1) {
        func_089848EC(1, D_08A22DBC);
        return -1;
    }
    if (loader->fixedBuffer != 0)
        buffer = 0;
    loader->count = func_08975FA0(loader->binder, loader->f20C, loader->f210, buffer, infos, capacity, 0);
    if (loader->count <= 0) {
        loader->status = 3;
        func_089848EC(0, D_08A22D8C);
        return -1;
    }
    if (loader->count > capacity) {
        loader->status = 3;
        func_089848EC(0, D_08A22D60);
        return -1;
    }
    loader->infos = infos;
    loader->capacity = capacity;
    loader->buffer = buffer;
    loader->size = size;
    loader->status = 1;
    loader->f228 = 0;
    loader->f240 = 0;
    loader->f244 = 0;
    loader->state = 1;
    loader->f224 = 0;
    return 0;
}
