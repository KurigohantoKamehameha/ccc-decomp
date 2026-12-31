#include "game/ref.h"
#include "game/addr.h"

struct Config { int f[10]; };
struct Pool { char pad00[0x5C]; REF(void) f5C; int f60; struct Config config; REF(void) condition; char f90[0x48]; REF(void) thread; char padDC[0x20]; };
struct ThreadConfig { REF_FUNCTION(void, run, (void)); REF(void) runArg; REF_FUNCTION(void, wake, (void)); REF(void) wakeArg; REF_FUNCTION(void, sleep, (void)); REF(void) sleepArg; int f18, f1C, f20, f24, f28, f2C, f30; };
extern void *memset(void *, int, UAddr);
extern void *func_0897729C(struct Pool *);
extern void *criCond_Create(void *, int);
extern void *func_089853F4(Addr, int, struct ThreadConfig *);
extern void func_08977070(struct Pool *);
extern void func_08977214(void);
extern void func_08977230(void);
extern void func_0897724C(void);

struct Pool *func_08976F28(struct Pool *pool, struct Config *config)
{
    struct ThreadConfig thread;
    void *condition;
    memset(pool, 0, 0xFC);
    pool->f5C = func_0897729C(pool);
    if (pool->f5C == 0) {
        func_08977070(pool);
        return 0;
    }
    pool->config = *config;
    if (pool->config.f[0] == 0)
        return pool;
    condition = criCond_Create(pool->f90, 0x48);
    pool->condition = condition;
    if (condition == 0) {
        func_08977070(pool);
        return 0;
    }
    thread.run = func_08977214;
    thread.runArg = pool;
    thread.sleep = func_0897724C;
    thread.sleepArg = condition;
    thread.wake = func_08977230;
    thread.wakeArg = condition;
    thread.f18 = pool->config.f[1];
    thread.f1C = pool->config.f[6];
    thread.f20 = pool->config.f[7];
    thread.f24 = pool->config.f[8];
    thread.f28 = pool->config.f[9];
    thread.f2C = pool->config.f[4];
    thread.f30 = pool->config.f[5];
    pool->thread = func_089853F4(pool->config.f[2], pool->config.f[3], &thread);
    if (pool->thread == 0) {
        func_08977070(pool);
        return 0;
    }
    return pool;
}
