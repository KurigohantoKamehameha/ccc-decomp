#include "game/file_funcs.h"

typedef int (*Fn)(int);
extern "C" Fn D_08A29A08;

int File_PickHeap(int a, int b)
{
    if (a == -1) {
        a = 3;
        if (D_08A29A08)
            a = D_08A29A08(b);
    }
    return a;
}
