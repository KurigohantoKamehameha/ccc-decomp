#include "game/unsized.h"
extern unsigned int __stack_chk_guard __attribute__((weak));
extern unsigned int sce_user_main_thread_name __attribute__((weak));
extern int sce_user_main_thread_priority __attribute__((weak));
extern char D_08A21200[UNSIZED];
extern int D_08A29A2C __attribute__((weak));
extern int D_08A29720 __attribute__((weak));
int sceKernelSetCompiledSdkVersion606(int);
int sceKernelSetCompilerVersion(int);
unsigned int sceKernelGetSystemTimeLow(void);
int sceKernelGetThreadId(void);
int sceKernelCreateThread(const char *, int (*)(int, void *), int, int, int, void *);
int sceKernelStartThread(int, int, void *);
int Crt_UserMain(int, void *);

int Crt_Start(int n, void *arg)
{
    const char *name;
    int pri, size, attr, id;
    sceKernelSetCompiledSdkVersion606(0x06060010);
    sceKernelSetCompilerVersion(0x00030306);
    if (&__stack_chk_guard) {
        unsigned int t = sceKernelGetSystemTimeLow();
        __stack_chk_guard = t ^ (t << 11);
        __stack_chk_guard = __stack_chk_guard ^ sceKernelGetThreadId() ^ (unsigned int)&__stack_chk_guard;
    }
    if (&sce_user_main_thread_name)
        name = (const char *)&sce_user_main_thread_name;
    else
        name = D_08A21200;
    pri = 0x20;
    if (&sce_user_main_thread_priority)
        pri = sce_user_main_thread_priority;
    size = 0x40000;
    if (&D_08A29A2C)
        size = D_08A29A2C << 10;
    if (&D_08A29720)
        attr = D_08A29720 | 0x80000000;
    else
        attr = 0x80000000;
    id = sceKernelCreateThread(name, Crt_UserMain, pri, size, attr, 0);
    if (id < 0)
        return 1;
    sceKernelStartThread(id, n, arg);
    return 0;
}
