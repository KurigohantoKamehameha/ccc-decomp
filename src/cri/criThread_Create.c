#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Thread { int id; REF(void) run; REF(void) arg; REF(const char) name; int priority; };
extern const char D_08A257D0[UNSIZED], D_08A25830[UNSIZED], D_08A25824[UNSIZED], D_08A257DC[UNSIZED], D_08A25800[UNSIZED];
extern void func_089874F4(void);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern void *memset(void *, int, UAddr);
extern int sceKernelGetThreadCurrentPriority(void);
extern int sceKernelCreateThread(const char *, void *, int, int, unsigned, void *);
extern int sceKernelStartThread(int, unsigned, void *);
extern int func_08985FB8(unsigned, void *);

struct Thread *criThread_Create(void *work, unsigned size, int stackSize, void *run, void *arg, const char *name)
{
    struct Thread *thread;
    func_089874F4();
    if (work == 0 || run == 0) {
        func_08984A78(0, D_08A257D0, -2);
        return 0;
    }
    if (size < 0x28) {
        func_08984A78(0, D_08A25830, -3);
        return 0;
    }
    if (stackSize <= 0)
        stackSize = 0x2000;
    memset(work, 0, size);
    thread = (struct Thread *)(((UAddr)work + 7) & ~7);
    if (name == 0)
        name = D_08A25824;
    thread->run = run;
    thread->arg = arg;
    thread->name = name;
    thread->priority = sceKernelGetThreadCurrentPriority();
    thread->id = sceKernelCreateThread(name, func_08985FB8, thread->priority, stackSize, 0, 0);
    if (thread->id <= 0) {
        func_089848EC(0, D_08A257DC);
        return 0;
    }
    if (sceKernelStartThread(thread->id, 4, &thread) != 0) {
        func_089848EC(0, D_08A25800);
        return 0;
    }
    return thread;
}
