#include "game/file_funcs.h"

extern "C" void func_0897C1E8(int);
extern "C" void func_0897C300(int, int *);
extern "C" void func_0896E640(void);
extern "C" int sceKernelDelayThread(unsigned int);

void File_WaitClose(int x)
{
    func_0897C1E8(x);
    for (;;) {
        int st;
        func_0897C300(x, &st);
        if (!st)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
}
