#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Config { int f[10]; };
struct Pool { char pad00[0x5C]; REF(void) f5C; int f60; struct Config config; };
extern const char D_08A22B84[UNSIZED];
extern int func_08976C6C(struct Config *);
extern void func_08984A78(int, const char *, int);
extern void func_08984668(void *, int);
extern void func_08984B70(void *, int, void *);
extern void *func_08984B80(void *, int, int);
extern void *func_0897729C(struct Pool *);
extern void *func_08976E1C(struct Pool *, void *, int);
extern void func_08977070(struct Pool *);

struct Pool *func_08976CD8(struct Config *config, void *work, int size)
{
    int heap[4];
    int needed = func_08976C6C(config);
    struct Pool *pool;
    void *buffer;
    if (needed < 0)
        return 0;
    if (work == 0 || size < needed) {
        func_08984A78(0, D_08A22B84, -2);
        return 0;
    }
    func_08984668(work, needed);
    func_08984B70(work, needed, heap);
    pool = (struct Pool *)func_08984B80(heap, 0xFC, 8);
    pool->f5C = func_0897729C(pool);
    if (pool->f5C == 0) {
        func_08977070(pool);
        return 0;
    }
    pool->config = *config;
    buffer = func_08984B80(heap, 0x98, 8);
    pool->config.f[2] = (Addr)buffer;
    if (func_08976E1C(pool, buffer, 0x98) == 0) {
        func_08977070(pool);
        return 0;
    }
    return pool;
}
