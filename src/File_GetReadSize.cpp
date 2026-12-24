#include "game/file_funcs.h"

extern "C" void func_0897C300(int, int *);
extern "C" void func_0897C370(int, long long *);

int File_GetReadSize(int x)
{
    long long v;
    int st;
    func_0897C300(x, &st);
    if (st == 2) {
        func_0897C370(x, &v);
        return (int)v;
    }
    return -1;
}
