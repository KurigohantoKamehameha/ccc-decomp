#include "game/unsized.h"
extern char D_08A21210[UNSIZED], D_08A21218[UNSIZED], D_08A21244[UNSIZED];
typedef struct Reent Reent;
extern Reent *user_reent_get(void) __attribute__((weak));
extern int user_reent_module(Reent *) __attribute__((weak));
Reent *func_0898C344(void);
int sceKernelPrintf(const char *, ...);
int sceKernelExitThread(int);
void _reclaim_reent(Reent *);
int sceKernelGetModuleId(void);
int sceKernelStopModule(int, int, void *, int *, void *);
int sceKernelUnloadModule(int);
int sceKernelStopUnloadSelfModuleWithStatus(int, int, void *, int *, void *);
void Crt_ExitThread(int status)
{
    int result;
    if (user_reent_get) {
        Reent *r = user_reent_get();
        int id;
        if (r != func_0898C344()) {
            sceKernelPrintf(D_08A21218, D_08A21210);
            sceKernelExitThread(status);
        }
        _reclaim_reent(r);
        id = user_reent_module(r);
        if (sceKernelGetModuleId() != id) {
            sceKernelStopModule(id, 0, 0, &result, 0);
            sceKernelUnloadModule(id);
            sceKernelExitThread(status);
        }
    }
    result = sceKernelStopUnloadSelfModuleWithStatus(1, 0, 0, 0, 0);
    sceKernelPrintf(D_08A21244, D_08A21210, result);
    __asm__ volatile ("break");
}
